/* config.h */

#pragma once

#ifndef PROJECT_ROBO_1012_CONFIG_H
#define PROJECT_ROBO_1012_CONFIG_H

#include <string>
#include <opencv2/opencv.hpp>

inline const std::string    imageFilePath       = "images/input.png";

inline const bool           usingDebugOutput    = false;

// 根据图片比例，决定保留下来的主体像素数
inline const auto           excludeRange        = [](cv::Mat _img) {return _img.cols * _img.rows / 6000; };
    
#endif // PROJECT_ROBO_1012_CONFIG_H