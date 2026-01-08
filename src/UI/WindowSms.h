#pragma once

#include <string>
#include <string_view>

#include <QDialog>
#include <QTimer>

class QLabel;
class QLineEdit;
class QPushButton;
class QCheckBox;

class WindowSms : public QDialog
{
    Q_OBJECT

public:
    explicit WindowSms(const std::string_view token, const std::string_view mobile, QWidget* parent = nullptr);

    std::string getScamSMS() const;
    bool getAutoLogin() const;

private:
    QLabel* titleLabel;
    QLineEdit* lineEdit;
    QPushButton* buttonBrowse;
    QCheckBox* checkBox;

    QPushButton* btnOk;
    QPushButton* btnCancel;

    std::string ScamSMS;
    std::string token;

    QTimer* countdownTimer = nullptr;
    int countdownSeconds = 60;
};
