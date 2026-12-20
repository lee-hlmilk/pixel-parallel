#include <iostream>
#include <cstdint>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <rerun.hpp>

int main(int argc, char** argv) {
    rerun::SpawnOptions opts;
    opts.memory_limit = "2GB"; // rolling buffer; drop oldest frame when hit full (rerun default is store old frames up to 75% of system RAM)

    // launch the viewer and connect rerun
    const auto rec = rerun::RecordingStream("pixel_parallel");
    rec.spawn(opts).exit_on_failure();

    cv::VideoCapture cap;
    if (argc > 1) {
        cap.open(argv[1]); // open video file path passed thru arg
    } else {
        cap.open(0); // open webcam
    }

    if (!cap.isOpened()) {
        std::cerr << "failed to get feed\n";
        return 1;
    }

    const bool is_webcam = (argc <= 1);
    if (is_webcam) {
        cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G')); // stream motion-jpeg if webcam supports 
        cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280); // change opencv's default: 640 x 480
        cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
        cap.set(cv::CAP_PROP_FPS, 30); // aims for this target FPS
    }

    cv::Mat frame;
    for (int64_t i = 0; cap.read(frame) && !frame.empty(); ++i) {
        // flips camera for webcam
        if (is_webcam) {cv::flip(frame, frame, 1);}

        // rerun need packed pixels with no row padding
        if (!frame.isContinuous()) {
            frame = frame.clone();
        }

        rec.set_time_sequence("frame", i);
        rec.log(
            "video/raw", 
            rerun::Image(
                frame.data, 
                rerun::WidthHeight(
                    static_cast<uint32_t>(frame.cols),
                    static_cast<uint32_t>(frame.rows)
                ),
                rerun::ColorModel::BGR
            )
        );
    };

    return 0;
}