#include "ConfigManager.h"

#include <QMutexLocker>

ConfigManager& ConfigManager::getInstance()
{
    static ConfigManager instance;
    return instance;
}

ConfigManager::ConfigManager(const QString& configFile, QObject* parent) :
    QObject(parent),
    m_settings(new QSettings(configFile, QSettings::IniFormat))
{
}

ConfigManager::~ConfigManager()
{
    m_settings->sync();
}

void ConfigManager::reload()
{
    m_settings->sync();
}

QVariant ConfigManager::getAppSettingThreadSafe(const QString& key,
                                                const QVariant& defaultValue)
{
    QMutexLocker locker(&m_mutex);
    return m_settings->value("AppSettings/" + key, defaultValue);
}

void ConfigManager::setAppSettingThreadSafe(const QString& key,
                                            const QVariant& value)
{
    QMutexLocker locker(&m_mutex);
    m_settings->setValue("AppSettings/" + key, value);
    m_settings->sync();
}

void ConfigManager::setAppSetting(const QString& key, const QVariant& value)
{
    m_settings->setValue("AppSettings/" + key, value);
    m_settings->sync();
}

QVariant ConfigManager::getAppSetting(const QString& key,
                                      const QVariant& defaultValue) const
{
    return m_settings->value("AppSettings/" + key, defaultValue);
}

void ConfigManager::setAutoExit(bool enable)
{
    setAppSetting("AutoExit", enable);
}

void ConfigManager::setAutoLogin(bool enable)
{
    setAppSetting("AutoLogin", enable);
}

void ConfigManager::setAutoScreen(bool enable)
{
    setAppSetting("AutoScreen", enable);
}

void ConfigManager::setDefaultAccount(const QString& account)
{
    setAppSetting("DefaultAccount", account);
}

bool ConfigManager::autoExit() const
{
    return getAppSetting("AutoExit", false).toBool();
}

bool ConfigManager::autoLogin() const
{
    return getAppSetting("AutoLogin", false).toBool();
}

bool ConfigManager::autoScreen() const
{
    return getAppSetting("AutoScreen", false).toBool();
}

QString ConfigManager::defaultAccount() const
{
    return getAppSetting("DefaultAccount", "").toString();
}
