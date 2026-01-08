#pragma once

#include <QObject>
#include <QSettings>
#include <QVariant>
#include <QScopedPointer>
#include <QMutex>

class ConfigManager final : public QObject
{
    Q_OBJECT

public:
    static ConfigManager& getInstance();

    void reload();

    QVariant getAppSettingThreadSafe(const QString& key,
                                     const QVariant& defaultValue = QVariant());
    void setAppSettingThreadSafe(const QString& key, const QVariant& value);

    void setAutoExit(bool enable);
    void setAutoLogin(bool enable);
    void setAutoScreen(bool enable);
    void setDefaultAccount(const QString& account);

    bool autoExit() const;
    bool autoLogin() const;
    bool autoScreen() const;
    QString defaultAccount() const;

private:
    explicit ConfigManager(const QString& configFile = "config.ini",
                           QObject* parent = nullptr);
    ~ConfigManager();

    void setAppSetting(const QString& key, const QVariant& value);
    QVariant getAppSetting(const QString& key,
                           const QVariant& defaultValue = QVariant()) const;

private:
    QScopedPointer<QSettings> m_settings;
    mutable QMutex m_mutex;

    Q_DISABLE_COPY_MOVE(ConfigManager)
};
