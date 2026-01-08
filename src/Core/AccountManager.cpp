#include "AccountManager.h"

#include <iostream>
#include <fstream>
#include <filesystem>

AccountManager::AccountManager(const std::string_view file) :
    m_file(file)
{
    if (std::filesystem::exists(m_file))
    {
        std::ifstream file(m_file);
        if (file.is_open())
        {
            const std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            file.close();
            accounts = nlohmann::json::parse(content);
            return;
        }
    }
    else
    {
        accounts = nlohmann::json::array();
        sync();
    }
}

AccountManager::~AccountManager()
{
}

AccountManager& AccountManager::getInstance()
{
    static AccountManager instance;
    return instance;
}

void AccountManager::sync()
{
    std::ofstream outFile(m_file);
    outFile << accounts.dump(4);
    outFile.close();
}

void AccountManager::addAccount(const std::string_view userName, const std::string_view uid, const std::string_view token, const std::string_view mobile, const std::string_view notes)
{
    nlohmann::json account;
    account["name"] = userName;
    account["uid"] = uid;
    account["token"] = token;
    account["note"] = notes;
    account["mobile"] = mobile;
    accounts.push_back(account);
    sync();
}

void AccountManager::deleteAccount(const int index)
{
    accounts.erase(accounts.begin() + index);
    sync();
}

std::string AccountManager::getAccountUid(const int index)
{
    return accounts[index]["uid"];
}

std::string AccountManager::getAccountName(const int index)
{
    return accounts[index]["name"];
}

std::string AccountManager::getAccountNote(const int index)
{
    return accounts[index]["note"];
}

std::string AccountManager::getAccountToken(const int index)
{
    return accounts[index]["token"];
}

std::string AccountManager::getAccountMobile(const int index)
{
    return accounts[index]["mobile"];
}

void AccountManager::setAccountNote(const int index, const std::string_view note)
{
    accounts[index]["note"] = note;
    sync();
}

int AccountManager::size()
{
    return accounts.size();
}
std::optional<size_t> AccountManager::findIndexByUid(const std::string& key, const std::string& value)
{
    if (!accounts.is_array())
        return std::nullopt;

    for (size_t i = 0; i < accounts.size(); ++i)
    {
        const auto& obj = accounts[i];
        if (obj.is_object() &&
            obj.contains(key) &&
            obj[key] == value)
        {
            return i;
        }
    }

    return std::nullopt;
}