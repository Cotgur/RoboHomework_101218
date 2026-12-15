/* temp.cpp */

#include <opencv2/opencv.hpp>

using namespace std;

int main(){
    cv::Mat img = cv::imread("C:\\Users\\Cotgur\\Desktop\\qrcode_1797318062845.jpg", cv::IMREAD_COLOR);
    
    const int h = img.rows;
    const int mid = h / 7 * 2;

    cv::Rect roi(0, mid, img.cols, h - mid);
    cv::Mat lower = img(roi);

    cv::Mat gray;
    cv::cvtColor(lower, gray, cv::COLOR_BGR2GRAY);
    cv::Mat maskGray;
    cv::threshold(gray, maskGray, 196, 255, cv::THRESH_BINARY);
    
    cv::Mat result = img.clone();       // 先复制原图
    cv::Mat bw3;
    cv::cvtColor(maskGray, bw3, cv::COLOR_GRAY2BGR); // 单通道 -> 3 通道
    bw3.copyTo(result(roi));            // 只覆盖下半部分

    cv::imwrite("C:\\Users\\Cotgur\\Desktop\\outputs\\out.png", result);
}