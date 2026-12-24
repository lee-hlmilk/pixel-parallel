#include "visualiser.hpp"

#include <iostream>
#include <string>

#ifdef _WIN32 //headers when compiling for windows
#define WIN32_LEAN_AND_MEAN //exclude rarely-used windows apis for faster compiles
#define NOMINMAX //prevent windows min/max macros from breaking std::min & std::max
#include <windows.h>
#include <shellapi.h> //windows header (ShellExecuteA)
#else
#include <cstdlib> //general-purpose utility functions
#endif

namespace {
constexpr std::string_view pink = "\033[95m";
constexpr std::string_view reset = "\033[0m";

void openBrowser(const std::string& url) {
#ifdef _WIN32 //ask windows to open url normally
    //nullptr is no parent window > action to perform > c-style string > no extra augments >  use default working directory > show window normally
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else //macos > std::system() executes a shell command & requires c-style string
    std::system(("open '" + url + "'").c_str()); //run open url in shell > single quotes keep url together as one argument
#endif
}
}

//https://rerun.com/docs/log/sinks-and-modes
//https://rerun.com/docs/visualize/extend#viewer-urls
bool Visualiser::start(bool headless, std::string_view savePath) {
    if (headless) {return true;}

    rec_.emplace("pixel_parallel"); //initialise rerun

    // for recording .rrd file
    if (!savePath.empty()) {
        if (const auto err = rec_->save(savePath); err.is_err()) {
            std::cerr << "failed to save recording to " << savePath << ": " << err.description << "\n";
            return false;
        }
        std::cout << pink << "recording to " << savePath << reset << "\n";
        return true;
    }

    rec_->serve_relay("127.0.0.1", 9876, "512MiB").value_or_exit();
    
    std::cout << pink << "press enter to open the viewer & start video..." << reset;
    //wait for enter & consume the full line (exit cleanly if stdin closes)
    std::string line;
    if (!std::getline(std::cin, line)) return false;

    const std::string url = "https://app.rerun.io/version/0.47.0/"
                            "?url=rerun%2Bhttp%3A%2F%2F127.0.0.1%3A9876%2Frelay";
    openBrowser(url);

    return true;
}  

void Visualiser::beginFrame(std::int64_t frameIndex){
    if (!rec_) return;
    //assign frame number
    rec_->set_time_sequence("frame", frameIndex);
}

void Visualiser::logFrame(std::string_view entityPath, const std::uint8_t* data, int width, int height) {
    if (!rec_ || data == nullptr) return;

    rec_->log( //stream frame to rerun
        entityPath,
        rerun::Image(
            data,
            rerun::WidthHeight(
                static_cast<std::uint32_t>(width),
                static_cast<std::uint32_t>(height)
            ),
            rerun::ColorModel::BGR
        )
    );
}