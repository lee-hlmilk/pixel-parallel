#include "capture.hpp"
#include "visualiser.hpp"

#include <iostream> //terminal input & output
#include <cstdint> //fixed-width integers
#include <opencv2/core.hpp> //image storage & basic operations
#include <string_view> //read-only string view
#include <string>

//int argc > argument count
//char** argv > argument vector > pointer
constexpr std::string_view pink = "\033[95m";
constexpr std::string_view reset = "\033[0m";

int main(int argc, char** argv) {
    bool headless = false;
    std::string videoPath;

    for (int i; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--headless") {headless = true;}
        else {videoPath = std::string(arg);}
    }

    Visualiser vis;
    if (!vis.start(headless)) return 0;

    Capture cap;
    const bool opened = videoPath.empty() ? cap.openWebcam() : cap.openVideo(videoPath);
    if (!opened) return 1;

    std::cout << pink << "\nstreaming video > press ctrl+c to stop\n"<< reset;

    cv::Mat frame;
    for (std::int64_t i = 0; cap.read(frame); ++i) {
        vis.beginFrame(i);
        vis.logFrame("video/raw", frame.data, frame.cols, frame.rows);
    }
    return 0;
}