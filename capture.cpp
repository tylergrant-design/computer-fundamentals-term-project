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

    // Open the first camera
    cv::VideoCapture camera(0);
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

    // Save the last frame (will overwrite images/capture.bmp)
    return cv::imwrite(path, frame);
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

    // Load the photo
    Pix *image = pixRead(path.c_str());
    if (image == nullptr)
    {
        cout << "Cannot open " << path << "\n";
        return false;
    }

    // Read all the text in the photo
    ocr.SetPageSegMode(tesseract::PSM_SPARSE_TEXT);
    ocr.SetImage(image);
    char *raw = ocr.GetUTF8Text();
    string text;
    if (raw != nullptr)
        text = raw;
    delete[] raw;
    pixDestroy(&image);

    // Look at each group of 9 characters
    for (size_t i = 0; i + 9 <= text.size(); i++)
    {
        string part = text.substr(i, 9);
        if (is_banner(part))
        {
            *banner = part;
            return true;
        }
    }
    return false;
}
