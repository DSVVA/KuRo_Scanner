#pragma once

#include <string>
#include <string_view>

#include <nlohmann/json.hpp>

class AccountManager final
{
public:
    static AccountManager& getInstance();
    void addAccount(const std::string_view userName, const std::string_view uid, const std::string_view token, const std::string_view mobile, const std::string_view notes = "");
    void deleteAccount(const int index);

    std::string getAccountUid(const int index);
    std::string getAccountName(const int index);
    std::string getAccountNote(const int index);
    std::string getAccountToken(const int index);
    std::string getAccountMobile(const int index);

    void setAccountNote(const int index, const std::string_view note);
    int size();
    std::optional<size_t> findIndexByUid(const std::string& key, const std::string& value);

private:
    AccountManager(const std::string_view file = "account.json");
    ~AccountManager();
    AccountManager(const AccountManager& accountManager) = delete;
    const AccountManager& operator=(const AccountManager& accountManager) = delete;

    void sync();

    nlohmann::json accounts;
    std::string m_file;
};