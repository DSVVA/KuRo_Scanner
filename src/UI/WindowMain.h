#pragma once

#include <vector>

#include <QRunnable>
#include <QMainWindow>

#include "LiveStreamLink.h"
#include "QRCodeForScreen.h"
#include "QRCodeForStream.h"
#include "ui_WindowMain.h"
#include "WindowLogin.h"
#include "WindowAbout.h"
#include "ConfigManager.h"
#include "AccountManager.h"

class WindowSms;

class WindowMain :
    public QMainWindow
{
    Q_OBJECT

public:
    WindowMain(QWidget* parent = nullptr);
    ~WindowMain();
    void insertTableItems(QString uid, QString userName, QString notes);
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;
public Q_SLOTS:
    void AddAccount();
    void SetDefaultAccount();
    void DeleteAccount();

    void pBtstartScreen(bool clicked);
    void pBtStream(bool clicked);
    void pBtStop();

    void checkBoxAutoScreen(bool clicked);
    void checkBoxAutoExit(bool clicked);
    void checkBoxAutoLogin(bool clicked);

    void islogin(const ScanRet ret, bool b);
    void loginConfirmTip(const GameType gameType, bool b);
    void getInfo(int x, int y);

    void updateNote(QTableWidgetItem* item);
Q_SIGNALS:
    void StopScanner();
    void AccountError();
    void LiveStreamLinkError(LiveStreamStatus status);
    void AccountNotSelected();
    void StartScanScreen();
    void StartScanLive();

private:
    void failure();
    void configInitUpdate();
    int countA = -1;
    Ui::WindowMain ui;

    QRCodeForScreen t1;
    QRCodeForStream t2;
    void liveIdError(const LiveStreamStatus status);
    int getSelectedRowIndex();
    bool checkDuplicates(const std::string uid);
    bool GetStreamLink(const std::string& roomid, std::string& url, std::map<std::string, std::string>& heards);
    void SetWindowToFront() const;
    WindowLogin* windowLogin{};
    WindowSms* windowSms{};
    ConfigManager& config_manager = ConfigManager::getInstance();
    AccountManager& account_manager = AccountManager::getInstance();
};