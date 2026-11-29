#pragma once

#include <string>
#include <vector>

#include <opencv2/wechat_qrcode.hpp>
#include <opencv2/opencv.hpp>

class QRScanner
{
public:
	QRScanner();
	~QRScanner();

	// 只取第一個（保留相容）
	void decodeSingle(const cv::Mat& img, std::string& qrCode);

	// 回傳這一幀裡偵測到的所有 QR
	void decodeMultiple(const cv::Mat& img, std::vector<std::string>& qrCodes);

private:
	cv::Ptr<cv::wechat_qrcode::WeChatQRCode> detector;
};