#include "WindowMain.h"

#include <fstream>
#include <filesystem>

#include <QMessageBox>
#include <QWindow>
#include <QRegularExpressionValidator>
#include <QStringList>
#include <QApplication>
#include <cpr/cpr.h>

#include "WindowSms.h"

WindowMain::WindowMain(QWidget* parent) :
    QMainWindow(parent),
    t1(this),
    t2(this)
{
    QApplication::setFont(QFont("微软雅黑", 9));
    ui.setupUi(this);
    connect(ui.action1_3, &QAction::triggered, this, &WindowMain::AddAccount);
    connect(ui.action1_4, &QAction::triggered, this, &WindowMain::SetDefaultAccount);
    connect(ui.action2_3, &QAction::triggered, this, &WindowMain::DeleteAccount);
    connect(ui.action1_2, &QAction::triggered, this, [this]() {
        WindowAbout WindowAbout(this);
        WindowAbout.exec();
    });
    connect(ui.action2_2, &QAction::triggered, this, []() {
        ShellExecuteW(NULL, L"open", L"https://github.com/Theresa-0328/KuRo_Scanner/issues", NULL, NULL, SW_SHOWNORMAL);
    });
    connect(ui.action1_5, &QAction::triggered, this, []() {
        ShellExecuteW(NULL, L"open", L".", NULL, NULL, SW_SHOWDEFAULT);
    });
    connect(ui.pBtstartScreen, &QPushButton::clicked, this, &WindowMain::pBtstartScreen);
    connect(this, &WindowMain::StopScanner, this, &WindowMain::pBtStop);
    connect(this, &WindowMain::StartScanScreen, this, [&]() {
        ui.pBtstartScreen->setText("监视屏幕中");
        ui.pBtstartScreen->setEnabled(true);
    });
    connect(this, &WindowMain::AccountError, this, [&]() {
        failure();
        pBtStop();
    });
    connect(this, &WindowMain::StartScanLive, this, [&]() {
        ui.pBtStream->setText("监视直播中");
        ui.pBtStream->setEnabled(true);
    });
    connect(this, &WindowMain::LiveStreamLinkError, this, [&](LiveStreamStatus status) {
        liveIdError(status);
    });
    connect(this, &WindowMain::AccountNotSelected, this, [&]() {
        QMessageBox::information(this, "提示", "没有选择任何账号", QMessageBox::Yes);
        pBtStop();
    });
    connect(ui.checkBoxAutoScreen, &QCheckBox::clicked, this, &WindowMain::checkBoxAutoScreen);
    connect(ui.checkBoxAutoExit, &QCheckBox::clicked, this, &WindowMain::checkBoxAutoExit);
    connect(ui.checkBoxAutoLogin, &QCheckBox::clicked, this, &WindowMain::checkBoxAutoLogin);
    connect(ui.pBtStream, &QPushButton::clicked, this, &WindowMain::pBtStream);
    connect(ui.tableWidget, &QTableWidget::cellClicked, this, &WindowMain::getInfo);
    connect(&t1, &QRCodeForScreen::loginResults, this, &WindowMain::islogin);
    connect(&t1, &QRCodeForScreen::loginConfirm, this, &WindowMain::loginConfirmTip);
    connect(&t2, &QRCodeForStream::loginResults, this, &WindowMain::islogin);
    connect(&t2, &QRCodeForStream::loginConfirm, this, &WindowMain::loginConfirmTip);
    connect(ui.tableWidget, &QTableWidget::itemChanged, this, &WindowMain::updateNote);

    QThreadPool::globalInstance()->setMaxThreadCount(QThread::idealThreadCount());

    QStringList header;
    header << "序号"
           << "UID"
           << "用户名"
           << "备注（双击修改）";
    ui.tableWidget->setColumnCount(4);
    ui.tableWidget->setHorizontalHeaderLabels(header);
    ui.tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui.tableWidget->setColumnWidth(0, 35);
    ui.tableWidget->setColumnWidth(1, 100);
    ui.tableWidget->setColumnWidth(2, 100);
    ui.tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    ui.tableWidget->verticalHeader()->setVisible(false);
    ui.tableWidget->horizontalHeader()->setFont(QFont("楷体", 11));
    ui.tableWidget->setAlternatingRowColors(true);

    ui.tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "padding: 1px;"
        "border: none;"
        "border-bottom: 1px solid rgb(75, 120, 154);"
        "border-right: 1px solid rgb(75, 120, 154);"
        "background-color:#e2e6e7;"
        "color:#333333;"
        "}");
    ui.label_3->setText(PROJECT_VERSION_STR);

    ui.tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui.tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui.tableWidget->setEditTriggers(QAbstractItemView::DoubleClicked);

    ui.lineEditLiveId->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+$"), this));
    ui.lineEditLiveId->setClearButtonEnabled(true);

    configInitUpdate();
}

WindowMain::~WindowMain()
{
    t1.stop();
    t2.stop();
}

void WindowMain::insertTableItems(QString uid, QString userName, QString notes)
{
    disconnect(ui.tableWidget, &QTableWidget::itemChanged, this, &WindowMain::updateNote);
    QTableWidgetItem* item[4]{};
    int nCount = ui.tableWidget->rowCount();
    ui.tableWidget->insertRow(nCount);
    item[0] = new QTableWidgetItem(QString("%1").arg(nCount + 1));
    ui.tableWidget->setItem(nCount, 0, item[0]);
    item[1] = new QTableWidgetItem(uid);
    ui.tableWidget->setItem(nCount, 1, item[1]);
    item[2] = new QTableWidgetItem(userName);
    ui.tableWidget->setItem(nCount, 2, item[2]);
    item[3] = new QTableWidgetItem(notes);
    ui.tableWidget->setItem(nCount, 3, item[3]);

    for (int i = 0; i < 3; i++)
    {
        QTableWidgetItem* item1 = ui.tableWidget->item(nCount, i);
        item1->setFlags(item1->flags() & ~Qt::ItemIsEditable);
    }
    connect(ui.tableWidget, &QTableWidget::itemChanged, this, &WindowMain::updateNote);
}

void WindowMain::AddAccount()
{
    if (t1.isRunning() || t2.isRunning())
    {
        QMessageBox::information(this, "错误", "请先停止识别！", QMessageBox::Yes);
        return;
    }
    windowLogin = new WindowLogin(this);
    connect(windowLogin, &WindowLogin::AddUserInfo, this, [this](const std::string name, const std::string token, const std::string uid, const std::string mobile) {
        if (checkDuplicates(uid.data()))
        {
            QMessageBox::information(this, "提示", "该账号已添加，无需重复添加", QMessageBox::Yes);
            return;
        }
        insertTableItems(QString::fromStdString(uid), QString::fromStdString(name), QString::fromStdString(""));
        QThreadPool::globalInstance()->start([this, token, uid, name, mobile] {
            account_manager.addAccount(name, uid, token, mobile);
        });
        QMessageBox::information(this, "提示", "添加成功", QMessageBox::Yes);
    });
    windowLogin->show();
}

void WindowMain::pBtstartScreen(bool clicked)
{
    ui.pBtstartScreen->setEnabled(false);
    ui.pBtStream->setEnabled(false);
    ui.pBtstartScreen->setText("加载中。。。");
    QApplication::processEvents();
    QThreadPool::globalInstance()->start([&, clicked]() {
        if (!clicked)
        {
            Q_EMIT StopScanner();
            return;
        }
        if (countA == -1)
        {
            Q_EMIT AccountNotSelected();
            return;
        }
        const std::string& token = account_manager.getAccountToken(countA);
        const std::string& uid = account_manager.getAccountUid(countA);
        const std::string& name = account_manager.getAccountName(countA);
        if (!CheckAccountValidity(uid, token))
        {
            Q_EMIT AccountError();
            return;
        }
        t1.setLoginInfo(uid, token);
        t1.start();
        Q_EMIT StartScanScreen();
    });
}

void WindowMain::pBtStream(bool clicked)
{
    ui.pBtstartScreen->setEnabled(false);
    ui.pBtStream->setEnabled(false);
    ui.pBtStream->setText("加载中。。。");
    QApplication::processEvents();

    QThreadPool::globalInstance()->start([&, clicked]() {
        if (!clicked)
        {
            Q_EMIT StopScanner();
            return;
        }
        if (countA == -1)
        {
            Q_EMIT AccountNotSelected();
            return;
        }
        std::string stream_link;
        std::map<std::string, std::string> heards;
        //检查直播间状态
        if (!GetStreamLink(ui.lineEditLiveId->text().toStdString(), stream_link, heards))
        {
            Q_EMIT StopScanner();
            return;
        }
        else
        {
            t2.setUrl(stream_link, heards);
        }
        const std::string& token = account_manager.getAccountToken(countA);
        const std::string& uid = account_manager.getAccountUid(countA);
        const std::string& name = account_manager.getAccountName(countA);
        if (!CheckAccountValidity(uid, token))
        {
            Q_EMIT AccountError();
            return;
        }
        t2.setLoginInfo(uid, token);
        t2.start();
        Q_EMIT StartScanLive();
    });
}

void WindowMain::closeEvent(QCloseEvent* event)
{
    t1.stop();
    t2.stop();
}

void WindowMain::showEvent(QShowEvent* event)
{
}

void WindowMain::islogin(const ScanRet ret, bool b)
{
    if (ret == ScanRet::SUCCESS && config_manager.autoExit() == true)
    {
        exit(0);
    }
    pBtStop();
    SetWindowToFront();
    QMessageBox* messageBox = new QMessageBox(this);
    auto Show_QMessageBox = [&](const QString& title, const QString& text) {
        messageBox->setIcon(QMessageBox::Information);
        messageBox->setWindowTitle(title);
        messageBox->setText(text);
        messageBox->addButton(QMessageBox::Yes);
        messageBox->show();
    };
    switch (ret)
    {
        using enum ScanRet;
    case UNKNOW:
        break;
    case FAILURE_1:
        Show_QMessageBox("提示", "扫码失败!");
        break;
    case FAILURE_2:
        Show_QMessageBox("提示", "扫码二次确认失败!");
        break;
    case LIVESTOP:
        Show_QMessageBox("提示", "直播中断!");
        break;
    case STREAMERROR:
        Show_QMessageBox("提示", "直播流初始化失败!");
        break;
    case SUCCESS:
        Show_QMessageBox("提示", "扫码成功!");
        break;
    case NeedSMSCode:
    {
        windowSms = new WindowSms(account_manager.getAccountToken(ui.tableWidget->currentRow()), account_manager.getAccountMobile(ui.tableWidget->currentRow()), this);

        if (windowSms->exec() == QDialog::Rejected)
        {
            return;
        }
        bool autoLogin = windowSms->getAutoLogin();
        std::string smsCode = windowSms->getScamSMS();
        delete windowSms;
        windowSms = nullptr;
        QThreadPool::globalInstance()->start([this, smsCode, autoLogin, b] {
            if (b)
            {
                t1.continueLastLogin(smsCode, autoLogin);
            }
            else
            {
                t2.continueLastLogin(smsCode, autoLogin);
            }
        });
    }
    break;
    default:
        break;
    }
}

void WindowMain::loginConfirmTip(const GameType gameType, bool b)
{
    QString info("正在使用账号" + ui.lineEditUname->text());
    switch (gameType)
    {
    case GameType::WutheringWaves:
        info += "\n登录鸣潮\n";
        break;
    default:
        break;
    }
    SetWindowToFront();
    QMessageBox* messageBox = new QMessageBox(this);
    messageBox->setWindowTitle("登录确认");
    messageBox->setText(info + "确认登录？");
    QAbstractButton* yesButton = messageBox->addButton("登录", QMessageBox::YesRole);
    QAbstractButton* noButton = messageBox->addButton("取消", QMessageBox::NoRole);
    messageBox->exec();
    pBtStop();
    if (messageBox->clickedButton() != yesButton)
    {
        return;
    }
    QThreadPool::globalInstance()->start([this, b] {
        if (b)
        {
            t1.continueLastLogin();
        }
        else
        {
            t2.continueLastLogin();
        }
    });
}

void WindowMain::checkBoxAutoScreen(bool clicked)
{
    int state = ui.checkBoxAutoScreen->checkState();
    if (config_manager.defaultAccount() == "")
    {
        ui.checkBoxAutoScreen->setChecked(false);
        QMessageBox::information(this, "提示", "你没有选择默认账号!", QMessageBox::Yes);
        return;
    }
    if (state == Qt::Checked)
    {
        config_manager.setAutoScreen(true);
    }
    else if (state == Qt::Unchecked)
    {
        config_manager.setAutoScreen(false);
    }
}

void WindowMain::checkBoxAutoExit(bool clicked)
{
    int state = ui.checkBoxAutoExit->checkState();
    if (state == Qt::Checked)
    {
        config_manager.setAutoExit(true);
    }
    else if (state == Qt::Unchecked)
    {
        config_manager.setAutoExit(false);
    }
}

void WindowMain::checkBoxAutoLogin(bool clicked)
{
    int state = ui.checkBoxAutoLogin->checkState();
    if (state == Qt::Checked)
    {
        config_manager.setAutoLogin(true);
    }
    else if (state == Qt::Unchecked)
    {
        config_manager.setAutoLogin(false);
    }
}

void WindowMain::liveIdError(const LiveStreamStatus status)
{
    switch (status)
    {
        using enum LiveStreamStatus;
    case Absent:
    {
        QMessageBox::information(this, "提示", "直播间不存在!", QMessageBox::Yes);
        return;
    }
    case NotLive:
    {
        QMessageBox::information(this, "提示", "直播间未开播！", QMessageBox::Yes);
        return;
    }
    case Error:
    {
        QMessageBox::information(this, "提示", "直播间未知错误!", QMessageBox::Yes);
        return;
    }
    default:
        return;
    }
    return;
}

int WindowMain::getSelectedRowIndex()
{
    QList<QTableWidgetItem*> item = ui.tableWidget->selectedItems();
    if (item.count() == 0)
    {
        return -1;
    }
    return ui.tableWidget->row(item.at(0));
}

bool WindowMain::checkDuplicates(const std::string uid)
{
    for (int i = 0; i < account_manager.size(); i++)
    {
        std::string m_uid = account_manager.getAccountUid(i);
        if (uid == m_uid)
        {
            return true;
        }
    }
    return false;
}

bool WindowMain::GetStreamLink(const std::string& roomid, std::string& url, std::map<std::string, std::string>& heards)
{
    std::uint32_t live_type = ui.comboBox->currentIndex();
    switch (live_type)
    {
    case 0:
    {
        LiveDouyin live(roomid);
        if (LiveStreamStatus status = live.GetLiveStreamStatus(); status != LiveStreamStatus::Normal)
        {
            Q_EMIT LiveStreamLinkError(status);
            return false;
        }
        url = live.GetLiveStreamLink();
        break;
    }
    case 1:
    {
        LiveBili live(roomid);
        if (LiveStreamStatus status = live.GetLiveStreamStatus(); status != LiveStreamStatus::Normal)
        {
            Q_EMIT LiveStreamLinkError(status);
            return false;
        }
        heards = {
            { "user_agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) \
            Chrome/110.0.0.0 Safari/537.36 Edg/110.0.1587.41" },
            { "referer", "https://live.bilibili.com" }
        };
        url = live.GetLiveStreamLink();
        break;
    }
    default:
        break;
    }
    return true;
}

void WindowMain::SetWindowToFront() const
{
    HWND hwnd = reinterpret_cast<HWND>(winId());
    if (GetForegroundWindow() == hwnd)
        return;
    ShowWindow(hwnd, SW_MINIMIZE);
    ShowWindow(hwnd, SW_SHOWNORMAL);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
    SetForegroundWindow(hwnd);
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

void WindowMain::failure()
{
    QMessageBox* messageBox = new QMessageBox(this);
    messageBox->setAttribute(Qt::WA_DeleteOnClose);
    messageBox->setText("登录状态失效，\n请重新添加账号！");
    messageBox->setWindowTitle("提示");
    messageBox->setIcon(QMessageBox::Information);
    messageBox->show();
}

void WindowMain::getInfo(int x, int y)
{
    QTableWidgetItem* item = ui.tableWidget->item(x, 2);
    QString cellText = item->text();
    ui.lineEditUname->setText(cellText);
    countA = x;
}

void WindowMain::SetDefaultAccount()
{
    int nCurrentRow = getSelectedRowIndex();
    if (nCurrentRow != -1)
    {
        QString content = ui.tableWidget->item(nCurrentRow, 1)->text();
        config_manager.setDefaultAccount(content);
        QMessageBox::information(this, "设置成功！", "勾选下方\"启动时自动监视屏幕\"\n将在下次启动时自动扫描并使用该账号登录", QMessageBox::Yes);
        return;
    }
    else
    {
        QMessageBox::information(this, "提示", "没有选择任何账号", QMessageBox::Yes);
        return;
    }
}

void WindowMain::DeleteAccount()
{
    int nCurrentRow = getSelectedRowIndex();
    if (nCurrentRow == -1)
    {
        QMessageBox::information(this, "提示", "没有选择任何账号", QMessageBox::Yes);
        return;
    }
    if (int re = QMessageBox::information(this, "删除确认", QString::fromStdString(std::format("你正在删除账号\n{}", account_manager.getAccountName(countA))), QMessageBox::Yes | QMessageBox::No);
        re != QMessageBox::Yes)
    {
        return;
    }
    //判断删除的账号是否为默认账号
    if (config_manager.defaultAccount().toStdString() == account_manager.getAccountUid(countA))
    {
        config_manager.setDefaultAccount("");
    }
    account_manager.deleteAccount(countA);

    //ui.tableWidget->setCurrentCell(nCurrentRow, QItemSelectionModel::Current);
    ui.tableWidget->removeRow(nCurrentRow);
    ui.tableWidget->clearSelection();
    ui.lineEditUname->setText("未选中");
    countA = -1;

    disconnect(ui.tableWidget, &QTableWidget::itemChanged, this, &WindowMain::updateNote);
    for (int i = 0; i < account_manager.size(); i++)
    {
        QTableWidgetItem* item = new QTableWidgetItem(QString("%1").arg(i + 1));
        ui.tableWidget->setItem(i, 0, item);
    }
    connect(ui.tableWidget, &QTableWidget::itemChanged, this, &WindowMain::updateNote);
}

void WindowMain::pBtStop()
{
    t1.stop();
    t2.stop();
    ui.pBtstartScreen->setText("监视屏幕");
    ui.pBtStream->setText("监视直播间");
    ui.pBtstartScreen->setChecked(false);
    ui.pBtStream->setChecked(false);
    ui.pBtstartScreen->setEnabled(true);
    ui.pBtStream->setEnabled(true);
}

void WindowMain::configInitUpdate()
{
    ui.tableWidget->blockSignals(true);
    for (int i = 0; i < account_manager.size(); i++)
    {
        insertTableItems(
            QString::fromStdString(account_manager.getAccountUid(i)),
            QString::fromStdString(account_manager.getAccountName(i)),
            QString::fromStdString(account_manager.getAccountNote(i)));
    }
    if (config_manager.autoScreen() && config_manager.defaultAccount() != "")
    {
        int index = *account_manager.findIndexByUid("uid", config_manager.defaultAccount().toStdString());
        countA = index;
        ui.pBtstartScreen->clicked(true);
        ui.pBtstartScreen->setChecked(true);
        ui.checkBoxAutoScreen->setChecked(true);
        ui.lineEditUname->setText(account_manager.getAccountName(index).c_str());
        ui.tableWidget->setCurrentCell(index, QItemSelectionModel::Select);
    }

    config_manager.autoExit() ? ui.checkBoxAutoExit->setChecked(true) : ui.checkBoxAutoExit->setChecked(false);
    config_manager.autoLogin() ? ui.checkBoxAutoLogin->setChecked(true) : ui.checkBoxAutoLogin->setChecked(false);
    config_manager.autoScreen() ? ui.checkBoxAutoScreen->setChecked(true) : ui.checkBoxAutoScreen->setChecked(false);

    ui.tableWidget->blockSignals(false);
}

void WindowMain::updateNote(QTableWidgetItem* item)
{
    QString text = item->text();
    account_manager.setAccountNote(item->row(), text.toStdString());
}