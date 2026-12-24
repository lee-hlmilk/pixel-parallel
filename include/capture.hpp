#pragma once

#include <opencv2/videoio.hpp> //webcam & video capture
#include <string>

class Capture {
public:
    bool openWebcam(int device_id = 0, int width = 1280, int height = 720, int fps = 30);
    bool openVideo(const std::string& path);

    // Reads next frame in-place (zero copy), validates CV_8UC3, mirrors webcam, ensures continuous
    bool read(cv::Mat& frame);

private:
    cv::VideoCapture cap_; //initialise video capture
    bool isWebcam_ = false;
};