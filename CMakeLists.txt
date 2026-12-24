cmake_minimum_required(VERSION 3.20)
project(pixel_parallel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) #disable compiler-specific extensions
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW) #use extraction timestamps
endif()

find_package(OpenCV 4.14.0 EXACT CONFIG REQUIRED
    COMPONENTS
        core #store & manipulate pixel data
        imgproc #resize, rotate & process images
        imgcodecs #read & write jpeg/png images
        videoio #capture webcam & video frames

    PATHS "${CMAKE_CURRENT_SOURCE_DIR}/deps/opencv" #local installation
    NO_DEFAULT_PATH #disable default search locations
)

# rerun
include(FetchContent) #enable dependency downloading

FetchContent_Declare(
    rerun_sdk #dependency name
    URL https://github.com/rerun-io/rerun/releases/download/0.47.0/rerun_cpp_sdk.zip
)

FetchContent_MakeAvailable(rerun_sdk) #download & configure rerun

add_executable(app 
    src/main.cpp
    src/capture.cpp
    src/visualiser.cpp
) #create executable

target_include_directories(app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(app PRIVATE
    rerun_sdk
    ${OpenCV_LIBS} #link requested opencv modules
)