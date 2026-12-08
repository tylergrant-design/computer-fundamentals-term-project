#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <conio.h>
#include <iostream>
#include <filesystem>
#include <opencv2/videoio.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include "capture.h"
#include "helpers.h"
using namespace std;

// ========== Camera Settings ==========
const int CAMERA_INDEX = 1;                     // 0 = first camera, 1 = second camera
const int FRAME_WIDTH = 1920;                   // requested resolution in pixels
const int FRAME_HEIGHT = 1080;                  // the camera uses the nearest size
const cv::Rect BANNER_AREA(740, 140, 440, 100); // x, y, width, height of the banner number in the photo
const cv::Size PREVIEW_SIZE(132, 30);           // terminal columns, pixel rows (2 pixel rows per line)
const int MIN_CONFIDENCE = 15;                  // Tesseract confidence in percent, tuned in testing
const int KEY_ENTER = '\r';
const int KEY_ESC = 27;

/**
 * @brief Shows the camera image in the terminal until the user presses Enter or Esc.
 * @param camera The open camera.
 * @param frame Gets the last frame when the user presses Enter.
 * @return true for Enter. false for Esc or a camera error.
 */
bool show_preview(cv::VideoCapture &camera, cv::Mat *frame)
{
    // Turn on colors and UTF-8 in the terminal
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(out, &mode);
    SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(CP_UTF8);

    // Remove keys pressed before the preview (for example an extra Enter from the scanner)
    while (_kbhit())
        _getch();

    cout << "\x1b[2J"; // clear the screen
    while (camera.read(*frame))
    {
        // Crop to the banner area. Stop if the photo is too small.
        cv::Rect area = BANNER_AREA & cv::Rect(0, 0, frame->cols, frame->rows);
        if (area.empty())
        {
            cout << "Photo too small to crop\n";
            return false;
        }
        cv::Mat small;
        cv::resize((*frame)(area), small, PREVIEW_SIZE, 0, 0, cv::INTER_AREA);

        string text = "\x1b[H"; // move the cursor to the top-left corner
        for (int y = 0; y < small.rows; y += 2)
        {
            for (int x = 0; x < small.cols; x++)
            {
                // OpenCV stores colors as blue, green, red
                cv::Vec3b top = small.at<cv::Vec3b>(y, x);
                cv::Vec3b bottom = small.at<cv::Vec3b>(y + 1, x);
                text += "\x1b[38;2;" + to_string(top[2]) + ";" + to_string(top[1]) + ";" + to_string(top[0]) + "m";
                text += "\x1b[48;2;" + to_string(bottom[2]) + ";" + to_string(bottom[1]) + ";" + to_string(bottom[0]) + "m";
                text += "\xE2\x96\x80"; // top half block: text color = top pixel, background = bottom pixel
            }
            text += "\x1b[0m\n"; // reset the colors at the end of the line
        }
        cout << text << "ENTER: take photo   ESC: cancel" << flush;

        // Check for a key, but do not wait for one
        if (_kbhit())
        {
            int key = _getch();
            if (key == KEY_ENTER || key == KEY_ESC)
            {
                cout << "\x1b[2J\x1b[H";  // clear the preview
                return key == KEY_ENTER; // true for ENTER, false for ESC
            }
        }
    }
    return false;
}

bool capture(string path)
{
    // Make the image folder if it is missing
    error_code ec;
    filesystem::create_directories(filesystem::path(path).parent_path(), ec);

    // Open the USB camera
    cv::VideoCapture camera(CAMERA_INDEX);
    if (!camera.isOpened())
    {
        cout << "Cannot Open Camera\n";
        return false;
    }

    // Ask for a high resolution
    // The camera uses the nearest size
    camera.set(cv::CAP_PROP_FRAME_WIDTH, FRAME_WIDTH);
    camera.set(cv::CAP_PROP_FRAME_HEIGHT, FRAME_HEIGHT);

    // Show the live preview until the user presses Enter.
    // The preview also gives the camera time to set its exposure.
    cv::Mat frame;
    if (!show_preview(camera, &frame))
        return false;

    if (frame.empty())
    {
        cout << "Image Capture Failed\n";
        return false;
    }

    // crop the photo
    cv::Rect banner_area = BANNER_AREA & cv::Rect(0, 0, frame.cols, frame.rows);
    if (banner_area.empty())
    {
        cout << "Photo too small to crop\n";
        return false;
    }

    // save the last frame (will overwrite images/capture.bmp)
    return cv::imwrite(path, frame(banner_area));
}

bool compile_DalCard(string *banner, string path)
{
    // nullptr error check. There is no place to save the banner number.
    if (banner == nullptr)
    {
        cout << "No place to save the banner number\n";
        return false;
    }

    // Start Tesseract and load english language
    tesseract::TessBaseAPI ocr;
    // nullptr: Tesseract finds eng.traineddata with the TESSDATA_PREFIX environment variable
    if (ocr.Init(nullptr, "eng") != 0)
    {
        cout << "Cannot start Tesseract\n";
        return false;
    }
    ocr.SetVariable("debug_file", "/dev/null"); // hide Tesseract info messages

    // Load the photo
    Pix *image = pixRead(path.c_str());
    if (image == nullptr)
    {
        cout << "Cannot open " << path << "\n";
        return false;
    }

    // Read all the text in the cropped photo (single line)
    ocr.SetPageSegMode(tesseract::PSM_SINGLE_LINE);
    ocr.SetImage(image);
    char *raw = ocr.GetUTF8Text();
    int conf = ocr.MeanTextConf();

    // compile text
    string text;
    if (raw != nullptr)
        text = raw;
    delete[] raw;
    pixDestroy(&image);

    // trim the added line end
    text = trim(text);

    // if confidence is below MIN_CONFIDENCE, manually input banner number
    if (conf < MIN_CONFIDENCE || text.size() != BANNER_LENGTH)
    {
        cout << "Read: " << text << " with " << conf << "% confidence\n";
        return false;
    }

    // The B is often misread, so replace first with 'B'
    text[0] = 'B';

    // replace all O's with 0's
    for (size_t i = 0; i < text.size(); i++)
    {
        if (text[i] == 'o' || text[i] == 'O')
            text[i] = '0';
    }

    // does the text match the format of a banner number
    if (is_banner(text))
    {
        *banner = text;
        cout << "Confidence: " << conf << "%\n";
        return true;
    }
    cout << "Banner read failure: " << text << "\n";
    return false;
}
