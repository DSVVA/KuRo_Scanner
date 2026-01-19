cmake_minimum_required(VERSION 3.26)
project(KuRo_Scanner
    VERSION 1.0.0
    LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

add_definitions(-DPROJECT_VERSION_STR="${PROJECT_VERSION}")

option(DEV "DEV" OFF)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    add_compile_options(/Zi /sdl /arch:AVX2 /utf-8)
    #add_compile_options("/analyze:external-")
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_link_options(/DEBUG /OPT:REF,ICF,LBR)
    endif()
endif()

include(FetchContent)

find_program(NUGET_EXE NAMES nuget PATHS ${CMAKE_CURRENT_SOURCE_DIR})
if(NOT NUGET_EXE)
    message("NUGET.EXE not found.")
    message(FATAL_ERROR "Please install this executable, and run CMake again.")
endif()
execute_process(COMMAND ${NUGET_EXE} install "Microsoft.Web.WebView2"-ExcludeVersion -OutputDirectory ${CMAKE_BINARY_DIR}/packages)
execute_process(COMMAND ${NUGET_EXE} install "Microsoft.Windows.ImplementationLibrary" -ExcludeVersion -OutputDirectory ${CMAKE_BINARY_DIR}/packages) 
include_directories(${CMAKE_BINARY_DIR}/packages/Microsoft.Web.WebView2/build/native/include)
link_directories(${CMAKE_BINARY_DIR}/packages/Microsoft.Web.WebView2//build/native/x64)
include_directories(${CMAKE_BINARY_DIR}/packages/Microsoft.Windows.ImplementationLibrary/include)

set(OPENSSL_USE_STATIC_LIBS TRUE)
find_package(OpenSSL REQUIRED)

#opencv
include_directories(./3rdparty/opencv/include)
link_directories(./3rdparty/opencv/staticlib)

#ffmpeg
include_directories(./3rdparty/ffmpeg/include)
link_directories(D:/Dev/ffmpeg/lib)
link_directories(./3rdparty/ffmpeg/lib)

include_directories(./3rdparty/cpp-httplib)

include_directories(./3rdparty/abogus_cpp)
link_directories(./3rdparty/abogus_cpp)

set(CPR_CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.14.1
)
FetchContent_MakeAvailable(cpr)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(nlohmann_json)

#QT
find_package(Qt6 COMPONENTS Widgets REQUIRED)

#QR-Code-generator
include_directories(./3rdparty/QR-Code-generator/cpp)
add_library(QR_Code_generator STATIC ./3rdparty/QR-Code-generator/cpp/qrcodegen.cpp)

if(NOT DEV)
    add_definitions(-DTESTSPEED)
    add_definitions(-DSHOW)
endif()

include_directories(src/Core)

add_subdirectory(src/UI)
add_subdirectory(src/Core)

if(NOT DEV)
    #target_link_options(KuRo_Scanner PRIVATE "/SUBSYSTEM:WINDOWS")
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
	include(Note/set_dev_test.cmake OPTIONAL)
endif()

set(FFMPEG_LIBRARIES)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    list(APPEND FFMPEG_LIBRARIES 
    libavcodec
    libavdevice
    libavfilter
    libavformat
    libavutil
    libpostproc
    libswresample
    libswscale
    )
else()
    list(APPEND FFMPEG_LIBRARIES 
    avcodec
    avdevice
    avfilter
    avformat
    avutil
    postproc
    swresample
    swscale
    )
endif()

set(PROJECT_LIBRARIES
    libScanCore
	"abogus$<$<CONFIG:Debug>:d>"

    # windows
    Ws2_32
    wldap32
    winmm
    Crypt32
    Normaliz
    Dbghelp

    # Qt6
    Qt6::Core
    Qt6::Widgets

    # opencv
    #ade$<$<CONFIG:Debug>:d>
    IlmImf$<$<CONFIG:Debug>:d>
    ittnotify$<$<CONFIG:Debug>:d>
    libjpeg-turbo$<$<CONFIG:Debug>:d>
    libopenjp2$<$<CONFIG:Debug>:d>
    libpng$<$<CONFIG:Debug>:d>
    libprotobuf$<$<CONFIG:Debug>:d>
    libtiff$<$<CONFIG:Debug>:d>
    libwebp$<$<CONFIG:Debug>:d>
    opencv_img_hash480$<$<CONFIG:Debug>:d>
    opencv_world480$<$<CONFIG:Debug>:d>
    #quirc$<$<CONFIG:Debug>:d>
    zlib$<$<CONFIG:Debug>:d>
    
    # ffmpeg
    ${FFMPEG_LIBRARIES}

    QR_Code_generator

    WebView2LoaderStatic
)

target_link_libraries(libScanCore PUBLIC 
	cpr::cpr
	OpenSSL::Crypto
	nlohmann_json::nlohmann_json)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_LIBRARIES})

set(Install_Directory "${CMAKE_INSTALL_PREFIX}/${PROJECT_NAME}_${PROJECT_VERSION}")

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${Install_Directory}
)

set(QT_DLL_FILES
    "$ENV{QTDIR}/bin/Qt6Core.dll"
    "$ENV{QTDIR}/bin/Qt6Widgets.dll"
    "$ENV{QTDIR}/bin/Qt6Gui.dll"
)

install(
    FILES 
	${CMAKE_BINARY_DIR}/bin/${PROJECT_NAME}.pdb
	${QT_DLL_FILES}
    DESTINATION 
	${Install_Directory}
)

install(
    FILES
    $ENV{QTDIR}/plugins/platforms/qdirect2d.dll
    $ENV{QTDIR}/plugins/platforms/qminimal.dll
    $ENV{QTDIR}/plugins/platforms/qoffscreen.dll
    $ENV{QTDIR}/plugins/platforms/qwindows.dll
    DESTINATION
    ${Install_Directory}/plugins/platforms
)

install(
    FILES
    $ENV{QTDIR}/plugins/styles/qmodernwindowsstyle.dll
    DESTINATION
    ${Install_Directory}/plugins/styles
)

install(
    DIRECTORY
    ScanModel
    DESTINATION
    ${Install_Directory}
)