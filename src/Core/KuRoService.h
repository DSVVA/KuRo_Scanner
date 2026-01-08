#pragma once

#include <nlohmann/json.hpp>

#include "KuRoApi.h"

enum class GameType
{
    UNKNOW = -1,
    PunishingGrayRaven = 2,
    WutheringWaves = 3
};

enum class ScanRet
{
    UNKNOW = -1,
    SUCCESS = 0,
    FAILURE_1 = 1,
    FAILURE_2 = 2,
    LIVESTOP = 3,
    STREAMERROR = 4,
    NeedSMSCode = 5
};

inline bool CheckAccountValidity(const std::string_view uid, const std::string_view token)
{
    auto res = KuRoApi::GetUserInfo(uid, token);
    if (!res)
    {
        return false;
    }
    auto json = nlohmann::json::parse(*res);
    if (json["code"].get<int>() != 200)
    {
        return false;
    }
    return true;
}

inline GameType GetQrCodeGameType(const std::string_view str)
{
    if (str.starts_with("G152#KURO"))
    {
        return GameType::WutheringWaves;
    }
    return GameType::UNKNOW;
}

inline bool LoginGameByQrCode(const std::string_view qrCode, const std::string_view token, GameType gameType = GameType::WutheringWaves)
{
    if (gameType == GameType::WutheringWaves)
    {
        auto res = KuRoApi::LoginGameByQrCode(qrCode, token);
        if (!res)
        {
            return false;
        }
        auto json = nlohmann::json::parse(*res);
        int code = json["code"].get<int>();
        if (code == 200)
        {
            return true;
        }
    }
    return false;
}

inline ScanRet ConfirmLoginGameByQrCode(const std::string_view qrCode, const std::string_view token, const std::string_view sms, bool autoLogin, GameType gameType = GameType::WutheringWaves)
{
    if (gameType == GameType::WutheringWaves)
    {
        auto res = KuRoApi::ConfirmLoginGameByQrCode(qrCode, token, autoLogin, sms);
        if (!res)
        {
            return ScanRet::FAILURE_2;
        }
        auto json = nlohmann::json::parse(*res);
        if (int code = json["code"].get<int>(); code == 200)
        {
            return ScanRet::SUCCESS;
        }
        else if (code == 2240)
        {
            return ScanRet::NeedSMSCode;
        }
    }
    return ScanRet::FAILURE_2;
}

inline bool GetScanLoginSms(const std::string_view token)
{
    auto res = KuRoApi::SendScanSms(token);
    if (!res)
    {
        return false;
    }
    return true;
}