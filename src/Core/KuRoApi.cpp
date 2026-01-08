#include "KuRoApi.h"

#include <iostream>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

namespace KuRoApi
{
const std::string devCode = "3dee77f8-1cb9-4cf6-a585-8677a867dab6";

std::optional<std::string> GetSmsCode(const std::string_view phoneNumber, const std::string_view geeTestData)
{
    auto geeTestDataJson = nlohmann::json::parse(geeTestData);
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/getSmsCode" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" } },
        cpr::Payload{
            { "mobile", phoneNumber.data() },
            { "geeTestData", geeTestDataJson.dump() } },
        cpr::Proxies{ { "http", "" }, { "https", "" } });

    //std::cout << geeTestDataJson.dump() << std::endl;
    //std::cout << r.text << std::endl;

    if (r.status_code == 200)
    {
        return r.text;
    }

    return std::nullopt;
}

std::optional<std::string> LoginByMobileCaptcha(const std::string_view phoneNumber, const std::string_view code)
{
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/sdkLogin" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" } },
        cpr::Payload{
            { "mobile", phoneNumber.data() },
            { "code", code.data() } },
        cpr::Proxies{ { "http", "" }, { "https", "" } });

    if (r.status_code == 200)
    {
        return r.text;
    }

    return std::nullopt;
}

std::optional<std::string> GetUserInfo(const std::string_view uid, const std::string_view token)
{
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/mineV2" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" },
                     { "token", token.data() } },
        cpr::Payload{ { "otherUserId", uid.data() } },
        cpr::Proxies{ { "http", "" }, { "https", "" } });
    if (r.status_code == 200)
    {
        //std::cout << r.text << std::endl;
        return r.text;
    }
    return std::nullopt;
}
std::optional<std::string> LoginGameByQrCode(const std::string_view qrcode, const std::string_view token)
{
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/auth/roleInfos" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" },
                     { "token", token.data() } },
        cpr::Payload{ { "qrCode", qrcode.data() } },
        cpr::Proxies{ { "http", "" }, { "https", "" } });
    if (r.status_code == 200)
    {
        //std::cout << r.text << std::endl;
        return r.text;
    }
    return std::nullopt;
}
std::optional<std::string> ConfirmLoginGameByQrCode(const std::string_view qrcode, const std::string_view token, bool autoLogin, const std::string_view sms_code)
{
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/auth/scanLogin" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" },
                     { "token", token.data() } },
        cpr::Payload{ { "autoLogin", autoLogin ? "true" : "false" },
                      { "qrCode", qrcode.data() },
                      { "id", "" },
                      { "verifyCode", sms_code.data() } },
        cpr::Proxies{ { "http", "" }, { "https", "" } });
    if (r.status_code == 200)
    {
        //std::cout << r.text << std::endl;
        return r.text;
    }
    return std::nullopt;
}
std::optional<std::string> SendScanSms(const std::string_view token)
{
    cpr::Response r = cpr::Post(
        cpr::Url{ "https://api.kurobbs.com/user/sms/scanSms" },
        cpr::Header{ { "Content-Type", "application/x-www-form-urlencoded" },
                     { "devCode", devCode },
                     { "source", "android" },
                     { "version", "2.5.0" },
                     { "versionCode", "2500" },
                     { "token", token.data() } },
        cpr::Body{ "geeTestData=" },
        cpr::Proxies{ { "http", "" }, { "https", "" } });
    if (r.status_code == 200)
    {
        //std::cout << r.text << std::endl;
        return r.text;
    }
    return std::nullopt;
}
}