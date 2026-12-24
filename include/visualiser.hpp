#pragma once

#include <cstdint> //fixed-width integers
#include <optional> //
#include <rerun.hpp>
#include <string_view> //read-only string view

class Visualiser {
public:
    bool start(bool headless = false); // allow headless to free CPU resource from rerun, better proper benchmark between non-parallel vs parallel
    void beginFrame(std::int64_t frameIndex);
    void logFrame(std::string_view entityPath, const std::uint8_t* data, int width, int height);

private:
    // stays empty in headless mode, constructed in start() to avoid init overhead
    std::optional<rerun::RecordingStream> rec_; 
};