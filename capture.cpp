#include <iostream>
#include <filesystem>
#include <opencv2/videoio.hpp>
#include <opencv2/imgcodecs.hpp>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include "capture.h"
#include "helpers.h"
using namespace std;

bool capture(string path)
{
    // Make the image folder if it is missing
    error_code ec;
    filesystem::create_directories(filesystem::path(path).parent_path(), ec);

    // Open the USB camera
    cv::VideoCapture camera(1);
    if (!camera.isOpened())
    {
        cout << "Cannot Open Camera\n";
        return false;
    }

    // Ask for a high resolution
    // The camera uses the nearest size
    camera.set(cv::CAP_PROP_FRAME_WIDTH, 1920);
    camera.set(cv::CAP_PROP_FRAME_HEIGHT, 1080);

    // Read about 1 second of frames for exposure calibration
    cv::Mat frame;
    for (int i = 0; i < 30; i++) // 30 * 33ms at 30fps is about a second
        camera.read(frame);

    if (frame.empty())
    {
        cout << "Image Capture Failed\n";
        return false;
    }

    // crop the photo
    cv::Rect banner_area(740, 140, 440, 100);
    banner_area &= cv::Rect(0, 0, frame.cols, frame.rows);
    if (banner_area.empty())
    {
        cout << "Photo too small to crop\n";
        return false;
    }

    // save the last frame (will overwrite images/capture.bmp)
    return cv::imwrite(path, frame(banner_area));
}

/**
 * @brief Shows the camera image in the terminal until the user presses Enter or Esc.
 * @param camera The open camera.
 * @param frame Gets the last frame when the user presses Enter.
 * @return true for Enter. false for Esc or a camera error.
 */
bool show_preview(cv::VideoCapture &camera, cv::Mat *frame)
{
    return false;
}

bool compile_DalCard(string *banner, string path)
{
    // Start Tesseract and load english language
    tesseract::TessBaseAPI ocr;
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

    // if confidence is bellow 50%, manually input banner number
    if (conf < 50 || text.size() != 9)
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
        return true;
    }
    cout << "Banner read failure: " << text << "\n";
    return false;
}
