cmake_minimum_required(VERSION 3.26)

add_library(libScanCore STATIC 
    "CryptoKit.cpp"
    "LiveStreamLink.cpp"
    "QRScanner.cpp"
    "ScreenScan.cpp"
    "CookieParser.hpp"
    "CreateUUID.hpp"
	"KuRoApi.h"
	"KuRoApi.cpp"
	"AccountManager.h" 
	"AccountManager.cpp" 
	"KuRoService.h")
