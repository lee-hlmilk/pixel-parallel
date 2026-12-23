#include <iostream> //terminal input & output
#include <cstdint> //fixed-width integers
#include <opencv2/core.hpp> //image storage & basic operations
#include <opencv2/videoio.hpp> //webcam & video capture
#include <rerun.hpp>

#include <string_view> //read-only string view
#include <cstdio> //standard input \ output
#include <cstdlib> //general-purpose utility functions
#include <string>

#ifdef _WIN32 //headers when compiling for windows
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN //exclude rarely-used windows apis for faster compiles
#endif
#ifndef NOMINMAX
#define NOMINMAX //prevent windows min/max macros from breaking std::min & std::max
#endif
#include <windows.h>
#include <shellapi.h> //windows header (ShellExecuteA)
#endif

constexpr std::string_view pink = "\033[95m";
constexpr std::string_view reset = "\033[0m";

//int argc > argument count
//char** argv > argument vector > pointer
int main(int argc, char** argv) {
    const bool iswebcam = (argc <= 1);

    //https://rerun.com/docs/log/sinks-and-modes
    //https://rerun.com/docs/visualize/extend#viewer-urls
    const rerun::RecordingStream rec("pixel_parallel"); //initialise rerun
    rec.serve_relay("127.0.0.1", 9876, "512MiB").value_or_exit();

    std::cout << pink << "press enter to open the viewer & start video..." << reset;
    //wait for enter > if terminal input closes instead, exit without starting capture.
    if (std::cin.get() == EOF) return 0;

    const std::string url = "https://app.rerun.io/version/0.47.0/"
                            "?url=rerun%2Bhttp%3A%2F%2F127.0.0.1%3A9876%2Frelay";

    //~shellexecutea()~ & ~std::system()~ were designed to work with c-style strings not c++ strings > both functions need a c-style string which .c_str() provides
#ifdef _WIN32 //ask windows to open url normally
    //nullptr is no parent window > action to perform > c-style string > no extra augments >  use default working directory > show window normally
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else //macos > std::system() executes a shell command & requires c-style string
    std::system(("open '" + url + "'").c_str()); //run open url in shell > single quotes keep url together as one argument
#endif

    cv::VideoCapture cap; //initialise video capture

    if (iswebcam) {
        cap.open(0); //open default webcam
    } else {
        cap.open(argv[1]); //open video file
    }

    if (!cap.isOpened()) {
        std::cerr << "failed to get feed\n";
        return 1;
    }

    if (iswebcam) {
        //request 720p at 30 fps
        cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280); //width
        cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720); //height
        cap.set(cv::CAP_PROP_FPS, 30); //target fps
    }

    std::cout << pink << "\nstreaming video > press ctrl+c to stop\n" << reset;

    cv::Mat frame; //store current frame

    for (std::int64_t i = 0; cap.read(frame); ++i) {

        //validate 8-bit > 3-channel image
        if (frame.type() != CV_8UC3) {
            std::cerr << "unsupported frame format\n";
            return 1;
        }

        if (iswebcam) { //flip webcam horizontally
            cv::flip(frame, frame, 1);
        }

        if (!frame.isContinuous()) { //ensure continuous pixel storage
            frame = frame.clone();
        }

        //assign frame number
        rec.set_time_sequence("frame", i);

        rec.log( //stream frame to rerun
            "video/raw",
            rerun::Image(
                frame.data, //pixel data
                rerun::WidthHeight(
                    static_cast<std::uint32_t>(frame.cols), //width
                    static_cast<std::uint32_t>(frame.rows) //height
                ),
                rerun::ColorModel::BGR //opencv colour order
            )
        );
    }

    return 0;
}