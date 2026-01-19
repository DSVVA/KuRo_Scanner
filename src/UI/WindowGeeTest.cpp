#include "WindowGeeTest.h"

#include <format>

int get_free_port()
{
    WSADATA wsaData;
    auto r = WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = 0;

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) != 0)
    {
        closesocket(sock);
        WSACleanup();
        return 0;
    }

    int len = sizeof(addr);
    if (getsockname(sock, (sockaddr*)&addr, &len) != 0)
    {
        closesocket(sock);
        WSACleanup();
        return 0;
    }

    int port = ntohs(addr.sin_port);
    closesocket(sock);
    WSACleanup();
    return port;
}

WindowGeeTest::WindowGeeTest(QWidget* parent) :
    QWidget(parent)
{
    setWindowFlags(Qt::Window);
    setFixedSize(QSize(400, 450));
    setWindowTitle("请完成验证");

    server = std::make_unique<httplib::Server>();
}

WindowGeeTest::~WindowGeeTest()
{
    if (webViewController)
    {
        webViewController->Close();
    }
}

void WindowGeeTest::closeEvent(QCloseEvent* event)
{
    if (webViewController)
    {
        webViewController->Close();
    }
    server->stop();
    serverThread.join();
}

void WindowGeeTest::InitGT4()
{
    constexpr std::string_view TemplateHtml{ R"(
		<html>
		<head>
		    <title>GeeTest</title>
		    <style>
		        #geetest-div {
		            align-items: center;
		        }
		    </style>
		</head>
		
		<body>
		    <div id="geetest-div"></div>
		</body>
		<script src="https://static.geetest.com//v4/gt4.js"></script>
		<script>
		    initGeetest4({
		        captchaId: "3f7e2d848ce0cb7e7d019d621e556ce2",
		        product: "bind",
		        clientType: "android"
		    }, function(captchaObj) {
		        captchaObj.onReady(function() {
		            captchaObj.showCaptcha();
		        }).onSuccess(function() {
					var result = captchaObj.getValidate();
					if (!result) {
						return alert('请完成验证');
					}
                    chrome.webview.postMessage(result);
		        }).onError(function() {
		        })
		    });
		</script>
		
		</html>)" };

    indexHtml = TemplateHtml;

    port = get_free_port();
    server->Get("/", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(indexHtml, "text/html; charset=utf-8");
    });

    serverThread = std::thread([this]() {
        server->listen("127.0.0.1", port);
    });
}

void WindowGeeTest::showEvent(QShowEvent* event)
{
    CreateCoreWebView2EnvironmentWithOptions(
        nullptr, nullptr, nullptr,
        Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>([this](HRESULT error, ICoreWebView2Environment* env) {
            if (!!error)
            {
                return error;
            }

            env->CreateCoreWebView2Controller(reinterpret_cast<HWND>(winId()),
                                              Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>([this](HRESULT error, ICoreWebView2Controller* controller) {
                                                  if (!!error)
                                                  {
                                                      return error;
                                                  }
                                                  webViewController = controller;
                                                  webViewController->get_CoreWebView2(&webView);
                                                  webViewController->put_Bounds({ 0, 0, width(), height() });

                                                  webView->get_Settings(&settings);
                                                  settings->put_IsStatusBarEnabled(false);

                                                  //webView->NavigateToString(indexHtml.c_str());
                                                  std::wstring url = L"http://127.0.0.1:" + std::to_wstring(port);
                                                  webView->Navigate(url.c_str());

                                                  webView->add_NewWindowRequested(
                                                      Microsoft::WRL::Callback<ICoreWebView2NewWindowRequestedEventHandler>(
                                                          [this](ICoreWebView2* sender, ICoreWebView2NewWindowRequestedEventArgs* args) {
                                                              args->put_Handled(TRUE);
                                                              return S_OK;
                                                          })
                                                          .Get(),
                                                      &webResourceRequestedToken);

                                                  webView->add_WebMessageReceived(
                                                      Microsoft::WRL::Callback<ICoreWebView2WebMessageReceivedEventHandler>(
                                                          [this](ICoreWebView2* sender, ICoreWebView2WebMessageReceivedEventArgs* args) {
                                                              LPWSTR message;
                                                              args->get_WebMessageAsJson(&message);
                                                              qDebug() << QString::fromWCharArray(message);
                                                              Q_EMIT postMessage(QString::fromWCharArray(message));
                                                              CoTaskMemFree(message);
                                                              return S_OK;
                                                          })
                                                          .Get(),
                                                      &webResourceRequestedToken);
                                                  return S_OK;
                                              }).Get());
            return S_OK;
        }).Get());
}