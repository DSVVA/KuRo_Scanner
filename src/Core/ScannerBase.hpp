#pragma once

#include <string>
#include <string_view>

class ScannerBase
{
public:
    std::string qrCode;
    std::string uid;
    std::string gameToken{};
};