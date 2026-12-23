cmake_minimum_required(VERSION 3.20) #requires cmake 3.20 or newer

get_filename_component(ROOT #get project root path
    "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE
)

set(VERSION "4.14.0") #opencv version
set(WORK "${ROOT}/.opencv") #temporary working folder
set(INSTALL "${ROOT}/deps/opencv") #local installation folder
set(ARCHIVE "${WORK}/opencv.tar.gz") #downloaded archive

file(MAKE_DIRECTORY "${WORK}") #create temporary folder

file(DOWNLOAD #download opencv without git history
    "https://github.com/opencv/opencv/archive/refs/tags/${VERSION}.tar.gz"
    "${ARCHIVE}" #save location
    TLS_VERIFY ON #verify https certificate
    SHOW_PROGRESS #display download progress
    STATUS DOWNLOAD_STATUS #store download status
)

list(GET DOWNLOAD_STATUS 0 CODE) #retrieve download status code

if(NOT CODE EQUAL 0) #check if download failed
    message(FATAL_ERROR "${DOWNLOAD_STATUS}")
endif()

file(ARCHIVE_EXTRACT #extract downloaded archive
    INPUT "${ARCHIVE}"
    DESTINATION "${WORK}"
)

execute_process( #configure opencv
    COMMAND "${CMAKE_COMMAND}" #run cmake
        -S "${WORK}/opencv-${VERSION}" #source directory
        -B "${WORK}/build" #build directory
        -G Ninja #use ninja to build

        "-DCMAKE_INSTALL_PREFIX=${INSTALL}" #install inside project
        -DCMAKE_BUILD_TYPE=Release #optimise performance
        -DBUILD_LIST=core,imgproc,imgcodecs,videoio #required modules

        #enabled options
        -DWITH_JPEG=ON #enable jpeg images
        -DWITH_PNG=ON #enable png images
        -DBUILD_JPEG=ON #build bundled jpeg library
        -DBUILD_PNG=ON #build bundled png library
        -DBUILD_ZLIB=ON #build bundled compression library

        #disabled build options
        -DBUILD_SHARED_LIBS=OFF #build static libraries
        -DBUILD_WITH_STATIC_CRT=OFF #use dynamic msvc runtime on windows
        -DBUILD_TESTS=OFF #disable unit tests
        -DBUILD_PERF_TESTS=OFF #disable performance tests
        -DBUILD_EXAMPLES=OFF #disable example programs
        -DBUILD_DOCS=OFF #disable documentation
        -DBUILD_JAVA=OFF #disable java bindings
        -DBUILD_opencv_apps=OFF #disable opencv utilities
        -DBUILD_opencv_python3=OFF #disable python bindings
        -DBUILD_opencv_world=OFF #disable combined opencv library

        #disabled dependencies
        -DWITH_ADE=OFF #disable graph api dependency
        -DWITH_FLATBUFFERS=OFF #disable tensorflow lite dependency
        -DWITH_PROTOBUF=OFF #disable protobuf dependency
        -DBUILD_PROTOBUF=OFF #disable bundled protobuf compilation
        -DWITH_FFMPEG=OFF #disable multimedia library
        -DWITH_GSTREAMER=OFF #disable multimedia framework
        -DWITH_IPP=OFF #disable intel performance library
        -DWITH_ITT=OFF #disable intel tracing tools
        -DWITH_OPENCL=OFF #disable opencl acceleration
        -DWITH_CUDA=OFF #disable nvidia gpu acceleration
        -DWITH_EIGEN=OFF #disable external linear algebra library
        -DWITH_LAPACK=OFF #disable numerical computing library
        -DWITH_OBSENSOR=OFF #disable orbbec depth camera support

        #disabled image formats
        -DWITH_TIFF=OFF #disable tiff format
        -DWITH_WEBP=OFF #disable webp format
        -DWITH_OPENEXR=OFF #disable openexr format
        -DWITH_OPENJPEG=OFF #disable jpeg 2000 format
        -DWITH_JASPER=OFF #disable jpeg 2000 library
        -DWITH_AVIF=OFF #disable avif format
        -DWITH_JPEGXL=OFF #disable jpeg xl format
        -DWITH_IMGCODEC_GIF=OFF #disable gif format
        -DWITH_IMGCODEC_HDR=OFF #disable hdr format
        -DWITH_IMGCODEC_SUNRASTER=OFF #disable sun raster format
        -DWITH_IMGCODEC_PXM=OFF #disable portable anymap formats
        -DWITH_IMGCODEC_PFM=OFF #disable floating-point image format

    COMMAND_ERROR_IS_FATAL ANY #stop if configuration fails
)

execute_process( #compile opencv
    COMMAND "${CMAKE_COMMAND}"
        --build "${WORK}/build" #build directory
        --parallel 4 #up to 4 concurrent build jobs
    COMMAND_ERROR_IS_FATAL ANY #stop if compilation fails
)

execute_process( #install compiled opencv
    COMMAND "${CMAKE_COMMAND}"
        --install "${WORK}/build" #copy libraries & headers to deps/opencv
    COMMAND_ERROR_IS_FATAL ANY #stop if installation fails
)

file(REMOVE_RECURSE "${WORK}") #delete temporary source & build files

message(STATUS "OpenCV installed: ${INSTALL}") #display installation path