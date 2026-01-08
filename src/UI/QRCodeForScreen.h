#pragma once

#include <functional>

#include <QMutex>
#include <QThread>

#include "ScannerBase.hpp"
#include "KuRoService.h"

class QRCodeForScreen final :
    public QThread,
    public ScannerBase
{
    Q_OBJECT
public:
    QRCodeForScreen(QObject* parent);
    ~QRCodeForScreen();
    Q_DISABLE_COPY_MOVE(QRCodeForScreen)

    void setLoginInfo(const std::string& uid, const std::string& token);
    void continueLastLogin(const std::string_view sms = "", bool autoLogin = false);
    void run();
    void stop();

Q_SIGNALS:
    void loginResults(const ScanRet ret, bool b);
    void loginConfirm(const GameType gameType, bool b);

private:
    void LoginOfficial();
    std::atomic<bool> m_stop;
    std::string m_name;
    GameType gametype{ GameType::UNKNOW };
    ScanRet ret{ ScanRet::UNKNOW };
    const int threadNumber{ 1 };
};