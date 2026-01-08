#pragma once

#include <string>
#include <string_view>
#include <optional>

namespace KuRoApi
{
std::optional<std::string> GetSmsCode(const std::string_view phoneNumber, const std::string_view geeTestData);

std::optional<std::string> LoginByMobileCaptcha(const std::string_view phoneNumber, const std::string_view code);

std::optional<std::string> GetUserInfo(const std::string_view uid, const std::string_view token);

std::optional<std::string> LoginGameByQrCode(const std::string_view qrcode, const std::string_view token);

std::optional<std::string> ConfirmLoginGameByQrCode(const std::string_view qrcode, const std::string_view token, bool autoLogin, const std::string_view sms_code);

std::optional<std::string> SendScanSms(const std::string_view token);
}