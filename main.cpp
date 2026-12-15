/* main.cpp */

#include <iostream>
#include <cstdio>
#include <string>
#include <windows.h>
#include <algorithm>
#include <filesystem>
#include <opencv2/opencv.hpp>

using std::string;
using std::cin, std::cout, std::endl;

#include "config.h"
#include "basic.h"

#define PtLst    std::vector<cv::Point>
#define MajorLst std::vector<PtLst> 

void __MAIN_INIT(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    __OPENCV_DEBUG_OUTPUT_OFF();
}

void PrintImage(cv::Mat image){
    cout << "--------------------------" << endl;
    cout << "Cols:     " << image.cols << endl;
    cout << "Rows:     " << image.rows << endl;
    cout << "Chanaels: " << image.channels() << endl;
    cout << "--------------------------" << endl << endl;
}

void ShowImage( cv::Mat image, string name = "show"){
    cv::namedWindow(name, cv::WINDOW_AUTOSIZE);
    cv::imshow(name, image);
    cv::moveWindow(name, 300, 100);
    cv::waitKey(0);
    cv::destroyAllWindows();
}

string prefix = "";
void SaveImage(cv::Mat image, string path, string pre = prefix){
    cv::imwrite(Utf8ToGbk("outputs/" + pre + path) , image);
}

std::vector<std::vector<cv::Point>> getTarget(cv::Mat _img){
    // 根据文档 4.5.4 
    // 好像 findContours 已经不会修改原图
    // 但教程说最嚎还是克隆一个再处理
    cv::Mat mask = _img.clone(); 
    std::vector<std::vector<cv::Point>> results;
    cv::findContours(mask, results, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    // 清除小于 excludeRange 规定的块
    const int range = excludeRange(_img);
    auto rmFc = [range](const std::vector<cv::Point>& ptLst){ return cv::contourArea(ptLst) < range; };
    auto rmPt = std::remove_if(results.begin(), results.end(), rmFc);
    results.erase(rmPt, results.end());

    return results;
}

int main(){
    prefix = "maskGray-";
    __MAIN_INIT();

    cv::Mat image = cv::imread(imageFilePath, cv::IMREAD_COLOR);

    if(image.empty()){
        cout << "File " << imageFilePath << " read error!" << endl;
        system("pause");
        return -1;
    }

    PrintImage(image);



    // cv::Mat gray, hsv, blurGray, blurMid;
    
    // 高斯模糊测试
    // cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    // ShowImage("gary", gray);
    // for(int i = 1;i <= 99;i += 6){
    //     cv::GaussianBlur(gray, blurGray, cv::Size(1, i), 0);
    //     ShowImage(blurGray,"blur " + std::to_string(i));
    // }
    
    // 中值测试
    // cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);
    // ShowImage("hsv", hsv);
    // for(int i = 1;i <= 99;i += 6){
    //     cv::medianBlur(image, blurMid, i);
    //     ShowImage(blurMid, "blur " + std::to_string(i));
    // }

    // cv::Mat gray, blurGray, blurColor;
    // cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    // cv::medianBlur(gray, blurGray, 5);
    // cv::GaussianBlur(image, blurColor, cv::Size(5, 5), 0);

    // 一：灰度 + 高斯滤波 + 固定阈值
    cv::Mat gray, blurGray, maskGray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, blurGray, cv::Size(5, 5), 0);
    cv::threshold(blurGray, maskGray, 120, 255, cv::THRESH_BINARY_INV);
    cout << "White point = " << cv::countNonZero(maskGray) << endl;
    // ShowImage(maskGray);
    SaveImage(blurGray, "0_blurGray.png");
    SaveImage(maskGray, "0_Gray.png");
    
    // 二：HSV + 中值滤波 + inRange
    cv::Mat hsv, blurHsv, maskHsv;
    cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);
    cv::medianBlur(hsv, blurHsv, 5);
    cv::inRange(blurHsv, cv::Scalar(35, 80, 80), cv::Scalar(85, 255, 255), maskHsv);
    cout << "White point = " << cv::countNonZero(maskHsv) << endl;
    // ShowImage(maskHsv);
    SaveImage(blurHsv, "0_blurHsv.png", "maskHsv-");
    SaveImage(maskHsv, "0_HSV.png", "maskHsv-");



    cv::Mat k3 = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    cv::Mat k7 = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7));

    // 观察 getStructuringElement
    // ShowImage(k3);
    // PrintImage(k3);
    // ShowImage(k7);
    // PrintImage(k7);



    cv::Mat startImg = maskGray;

    cv::Mat erodedImg, dilatedImg, openedImg, closedImg_k3, closedImg;
    cv::erode(startImg, erodedImg, k3);
    cv::dilate(startImg, dilatedImg, k3);
    cv::morphologyEx(startImg, openedImg, cv::MORPH_OPEN, k3);
    cv::morphologyEx(startImg, closedImg_k3, cv::MORPH_CLOSE, k3);  // 对闭运算采用 k3 核测试 各主体差别不大，但是无法完全填充
    cv::morphologyEx(startImg, closedImg, cv::MORPH_CLOSE, k7);

    SaveImage(erodedImg, "1_腐蚀.png");
    SaveImage(dilatedImg, "2_膨胀.png");
    SaveImage(openedImg, "3_开区间.png");
    SaveImage(closedImg, "4_闭区间.png");
    SaveImage(closedImg_k3, "5_闭区间_k3.png");

    MajorLst eroded = getTarget(erodedImg);
    MajorLst dilated = getTarget(dilatedImg);
    MajorLst opened = getTarget(openedImg);
    MajorLst closed = getTarget(closedImg);
    MajorLst closed_k3 = getTarget(closedImg_k3);

    auto PrintTargetData = [](MajorLst& ml, string name){
        cout << name << " 主体数量： " << ml.size() << endl;
        for(const auto& ptLst : ml)
            cout << "Rect： " << cv::contourArea(ptLst) << endl;
    };

    PrintTargetData(eroded, "eroded");
    ShowImage(erodedImg, "1_腐蚀.png");

    PrintTargetData(dilated, "dilated");
    ShowImage(dilatedImg, "2_膨胀.png");

    PrintTargetData(opened, "opened");
    ShowImage(openedImg, "3_开区间.png");

    PrintTargetData(closed, "closed");
    ShowImage(closedImg, "4_闭区间.png");

    PrintTargetData(closed_k3, "closed");
    ShowImage(closedImg_k3, "5_闭区间.png");

    /*
    eroded 主体数量： 6
    Rect： 4714
    Rect： 9833.5
    Rect： 9985
    Rect： 19216
    Rect： 10850
    Rect： 11378
    dilated 主体数量： 6
    Rect： 5354
    Rect： 10813.5
    Rect： 11049
    Rect： 20376
    Rect： 11810
    Rect： 12602
    opened 主体数量： 6
    Rect： 5030
    Rect： 10319.5
    Rect： 10509
    Rect： 19792
    Rect： 11326
    Rect： 11986
    closed 主体数量： 6
    Rect： 5030
    Rect： 10319.5
    Rect： 10513
    Rect： 19792
    Rect： 11326
    Rect： 11986
*/

    auto DrawTarget = [](cv::Mat& img, PtLst pl){
        cv::Moments m = cv::moments(pl);
        // cout << m.m00 << " " << m.m01 << " " << m.m10 << endl;
        if(m.m00 == 0)
            return;
        
        std::int32_t x = m.m10 / m.m00;
        std::int32_t y = m.m01 / m.m00;
        cv::circle(img, cv::Point(x, y), 4, cv::Scalar(255, 0, 0), -1);
        
        cv::Rect rect = cv::boundingRect(pl);
        cv::RotatedRect rectMin = cv::minAreaRect(pl);

        cv::rectangle(img, rect, cv::Scalar(0, 255, 0), 4);

        cv::Point2f pt[4];
        rectMin.points(pt);

        for(int i = 0;i < 4;i ++)
            cv::line(img, pt[i], pt[(i + 1) % 4], cv::Scalar(0, 0, 255), 4);
    };

    // 测试 m00 m10 m01 计算
    // cv::Point2f pt2s[3] = {{1,1},{3,1},{2,5}};
    // PtLst pts(pt2s, pt2s + 3);
    // DrawTarget(pts);

    int i = 0;
    string __mask[4] = {"eroded", "dilated", "opened", "closed"};
    for(MajorLst _mask : {eroded, dilated, opened, closed}){
        cv::Mat final = image.clone();
        for(const auto& pts : _mask)
            DrawTarget(final, pts);
        
        string name = "Final-" + __mask[i ++] + ".png";
        ShowImage(final, name);
        SaveImage(final, name);
    }

    system("pause");
    return 0;
}