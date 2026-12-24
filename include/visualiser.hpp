#pragma once

#include <cstdint> //fixed-width integers
#include <optional>
#include <rerun.hpp>
#include <string_view> //read-only string view

class Visualiser {
public:
    // Modes:
    // headless = true > allow headless to free CPU resource from rerun, better proper benchmark between non-parallel vs parallel
    // savePath non-empty > record to .rrd file for replay
    // otherwise live web viewer
    bool start(bool headless = false, std::string_view savePath = {});
    void beginFrame(std::int64_t frameIndex);
    void logFrame(std::string_view entityPath, const std::uint8_t* data, int width, int height);

private:
    // stays empty in headless mode, constructed in start() to avoid init overhead
    std::optional<rerun::RecordingStream> rec_; 
};