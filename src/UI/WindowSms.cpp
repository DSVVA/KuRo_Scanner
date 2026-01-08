#include "WindowSms.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QCloseEvent>
#include <QThreadPool>

#include "KuRoService.h"

WindowSms::WindowSms(const std::string_view token, const std::string_view mobile, QWidget* parent) :
    token(token),
    QDialog(parent)
{
    setWindowTitle("短信验证");
    resize(420, 190);

    titleLabel = new QLabel("登录需要短信二次验证\n请使用" + QString(mobile.data()) + "接收验证码", this);
    titleLabel->setAlignment(Qt::AlignCenter);

    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(13);
    titleLabel->setFont(titleFont);

    lineEdit = new QLineEdit(this);
    lineEdit->setMinimumHeight(32);
    lineEdit->setPlaceholderText("在这里输入短信验证码");

    buttonBrowse = new QPushButton("发送验证码", this);
    buttonBrowse->setMinimumSize(110, 32);

    checkBox = new QCheckBox("记住本次验证", this);

    auto* hInputLayout = new QHBoxLayout;
    hInputLayout->addWidget(lineEdit);
    hInputLayout->addWidget(buttonBrowse);

    btnOk = new QPushButton("确定", this);
    btnCancel = new QPushButton("取消", this);

    btnOk->setMinimumSize(90, 32);
    btnCancel->setMinimumSize(90, 32);

    auto* hBottomLayout = new QHBoxLayout;
    hBottomLayout->addStretch();
    hBottomLayout->addWidget(btnOk);
    hBottomLayout->addStretch();
    hBottomLayout->addWidget(btnCancel);
    hBottomLayout->addStretch();

    auto* vLayout = new QVBoxLayout(this);
    vLayout->addWidget(titleLabel);
    vLayout->addSpacing(10);
    vLayout->addLayout(hInputLayout);
    vLayout->addWidget(checkBox);
    vLayout->addStretch();
    vLayout->addLayout(hBottomLayout);

    setLayout(vLayout);

    connect(buttonBrowse, &QPushButton::clicked, this, [this]() {
        buttonBrowse->setEnabled(false);
        buttonBrowse->setText("重新发送(60s)");
        countdownSeconds = 60;
        countdownTimer->start();
        QThreadPool::globalInstance()->start([this] {
            GetScanLoginSms(this->token);
        });
    });

    connect(btnOk, &QPushButton::clicked, this, &QDialog::accept);
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);

    countdownTimer = new QTimer(this);
    countdownTimer->setInterval(1000);
    connect(countdownTimer, &QTimer::timeout, this, [this]() {
        countdownSeconds--;

        if (countdownSeconds > 0)
        {
            buttonBrowse->setText(
                QString("重新发送(%1s)").arg(countdownSeconds));
        }
        else
        {
            countdownTimer->stop();
            buttonBrowse->setEnabled(true);
            buttonBrowse->setText("发送验证码");
            countdownSeconds = 60;
        }
    });
}

std::string WindowSms::getScamSMS() const
{
    return lineEdit->text().toStdString();
}

bool WindowSms::getAutoLogin() const
{
    return checkBox && checkBox->isChecked();
}
