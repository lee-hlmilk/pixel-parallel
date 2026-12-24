#include "capture.hpp"
#include "visualiser.hpp"

#include <csignal>
#include <iostream> //terminal input & output
#include <cstdint> //fixed-width integers
#include <opencv2/core.hpp> //image storage & basic operations
#include <string_view> //read-only string view
#include <string>

namespace {
constexpr std::string_view pink = "\033[95m";
constexpr std::string_view reset = "\033[0m";

volatile std::sig_atomic_t gStop = 0;

void handleSigint(int) {
    gStop = 1;
}
}

//int argc > argument count
//char** argv > argument vector > pointer
int main(int argc, char** argv) {
    bool headless = false;
    std::string savePath;
    std::string videoPath;

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--headless") {headless = true;}
        else if (arg == "--save" && i + 1 < argc) {savePath = argv[++i];}
        else {videoPath = std::string(arg);}
    }

    //graceful ctrl+c handler
    std::signal(SIGINT, handleSigint);

    Visualiser vis;
    if (!vis.start(headless, savePath)) return 0;

    Capture cap;
    const bool opened = videoPath.empty() ? cap.openWebcam() : cap.openVideo(videoPath);
    if (!opened) return 1;

    std::cout << pink << "\nstreaming video > press ctrl+c to stop\n"<< reset;

    cv::Mat frame;
    for (std::int64_t i = 0; !gStop && cap.read(frame); ++i) {
        vis.beginFrame(i);
        vis.logFrame("video/raw", frame.data, frame.cols, frame.rows);
    }

    std::cout << pink << "\nstopped cleanly\n" << reset;
    return 0; // destructors: close webcam, flush rerun .rrd file
}