#pragma once

#include <string>
#include <string_view>
#include <memory>
#include <thread>

#include <httplib.h>
#include <Windows.h>

#include <QWidget>
#include <WebView2.h>
#include <wil/com.h>
#include <wrl.h>

namespace httplib
{
class Server;
}

class WindowGeeTest : public QWidget
{
    Q_OBJECT
public:
    WindowGeeTest(QWidget* parent = nullptr);
    ~WindowGeeTest();
    void InitGT4();
Q_SIGNALS:
    void postMessage(const QString& Message);

protected:
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    wil::com_ptr<ICoreWebView2Controller> webViewController{};
    wil::com_ptr<ICoreWebView2> webView{};
    wil::com_ptr<ICoreWebView2Settings> settings;
    EventRegistrationToken webResourceRequestedToken{};
    std::string indexHtml{};
    wil::com_ptr<ICoreWebView2Environment> webViewEnv;
    std::unique_ptr<httplib::Server> server;
    int port{};
    std::thread serverThread;
};