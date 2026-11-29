#include "QRCodeForScreen.h"

#include <chrono>
#include <thread>

#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include <QThreadPool>

#include "QRScanner.h"
#include "ScreenScan.h"
#include "ScreenShotDXGI.hpp"
#include "ConfigManager.h"

#define DELAYED 200

QRCodeForScreen::QRCodeForScreen(QObject* parent) :
    QThread(parent),
    m_stop(false)
{
}

QRCodeForScreen::~QRCodeForScreen()
{
    if (!this->isInterruptionRequested())
    {
        m_stop.store(false);
    }
    this->requestInterruption();
    this->wait();
}

void QRCodeForScreen::setLoginInfo(const std::string& uid, const std::string& token)
{
    this->uid = uid;
    this->gameToken = token;
}

void QRCodeForScreen::LoginOfficial()
{
    QThreadPool threadPool;
    threadPool.setMaxThreadCount(threadNumber);
    std::mutex mtx;
    ScreenShotDXGI screenshotdxgi;
    int w{ 0 };
    int h{ 0 };
    screenshotdxgi.InitDevice();
    screenshotdxgi.InitDupl(0, w, h);
    long mBufferSize = w * h * 4;
    uint8_t* mBuffer = new UCHAR[mBufferSize];
    while (m_stop.load())
    {
        screenshotdxgi.getFrame(100);
        screenshotdxgi.copyFrameToBuffer(&mBuffer, mBufferSize);
        cv::Mat img;
        cv::resize(cv::Mat(h, w, CV_8UC4, mBuffer), img, { 1280, 720 });
#ifndef SHOW
        cv::imshow("Video_Stream", img);
        cv::waitKey(1);
#endif
        threadPool.tryStart([&, img = std::move(img)]() {
            thread_local QRScanner qrScanners;
            std::vector<std::string> codes;
            qrScanners.decodeMultiple(img, codes);

            if (codes.empty())
                return;

            for (const auto& str : codes)
            {
                if (gametype = GetQrCodeGameType(str); gametype == GameType::UNKNOW)
                    continue;

                if (qrCode == str)
                    continue;

                if (!mtx.try_lock())
                    return;

                if (!m_stop.load())
                {
                    mtx.unlock();
                    return;
                }

                if (LoginGameByQrCode(str, gameToken, gametype))
                {
                    qrCode = str;
                    if (ConfigManager::getInstance().autoLogin())
                    {
                        continueLastLogin();
                    }
                    else
                    {
                        Q_EMIT loginConfirm(gametype, true);
                    }
                    stop();
                    mtx.unlock();
                    return;
                }
                else
                {
                    // 這個碼失敗，繼續試下一個，不 stop
                    // 如果需要提示失敗可以在這裡 emit
                    // Q_EMIT loginResults(ScanRet::FAILURE_1, true);
                }
                mtx.unlock();
            }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAYED));
        screenshotdxgi.doneWithFrame();
    }
    delete[] mBuffer;
}

void QRCodeForScreen::continueLastLogin(const std::string_view sms, bool autoLogin)
{
    auto b = ConfirmLoginGameByQrCode(qrCode, gameToken, sms, autoLogin);
    switch (b)
    {
        using enum ScanRet;
    case SUCCESS:
    {
        Q_EMIT loginResults(ScanRet::SUCCESS, true);
    }
    break;
    case FAILURE_2:
    {
        Q_EMIT loginResults(ScanRet::FAILURE_2, true);
    }
    break;
    case NeedSMSCode:
    {
        Q_EMIT loginResults(ScanRet::NeedSMSCode, true);
    }
    break;
    default:
        break;
    }
}

void QRCodeForScreen::run()
{
    ret = ScanRet::UNKNOW;
    m_stop.store(true);
#ifndef SHOW
    cv::namedWindow("Video_Stream", cv::WINDOW_AUTOSIZE);
#endif
    LoginOfficial();
#ifndef SHOW
    cv::destroyWindow("Video_Stream");
#endif
    //ScreenError
}

void QRCodeForScreen::stop()
{
    m_stop.store(false);
}