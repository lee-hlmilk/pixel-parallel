#include "capture.hpp"

#include <iostream>

bool Capture::openWebcam(int device_id, int width, int height, int fps) {
    isWebcam_ = true;
    if (!cap_.open(device_id)) {
        std::cerr << "failed to open webcam\n";
        return false;
    }

    cap_.set(cv::CAP_PROP_FRAME_WIDTH, width);
    cap_.set(cv::CAP_PROP_FRAME_HEIGHT, height);
    cap_.set(cv::CAP_PROP_FPS, fps);
    return true;
}

bool Capture::openVideo(const std::string& path) {
    isWebcam_ = false;
    if (!cap_.open(path)) {
        std::cerr << "failed to open video file\n";
        return false;
    }
    return true;
}

bool Capture::read(cv::Mat& frame) { //store current frame
    if (!cap_.read(frame) || frame.empty()) {
        return false;
    }

    //validate 8-bit > 3-channel image
    if (frame.type() != CV_8UC3) {
        std::cerr << "unsupported frame format\n";
        return false;
    }

    if (isWebcam_) { //flip webcam horizontall
        cv::flip(frame, frame, 1);
    }

    if (!frame.isContinuous()) { //ensure continuous pixel storage
        frame = frame.clone();
    }

    return true;
}