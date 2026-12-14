/*      basic.cpp       */

#include <string>
#include <iostream>
#include <stdexcept>
#include <windows.h>
#include <opencv2/opencv.hpp>
#include <opencv2/core/utils/logger.hpp>

#include "basic.h"
#include "config.h"

using std::cin, std::cout, std::endl;

void __OPENCV_DEBUG_OUTPUT_OFF(){
    if(usingDebugOutput)
        return;
    
    #ifdef _DEBUG
        cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);
        cout << "Opencv Debug off" << endl;
    #endif // _DEBUG

}

std::string Utf8ToGbk(const std::string& utf8_str) {
    int wide_len = MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
    if(wide_len == 0)
        return (std::string)"convertError:" + utf8_str;
    
    std::wstring wide_str(wide_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0], wide_len);
    
    int gbk_len = WideCharToMultiByte(CP_ACP, 0, wide_str.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if(gbk_len == 0)
        return (std::string)"convertError:" + utf8_str;
    
    std::string gbk_str(gbk_len, 0);
    WideCharToMultiByte(CP_ACP, 0, wide_str.c_str(), -1, &gbk_str[0], gbk_len, nullptr, nullptr);

    if(!gbk_str.empty() && gbk_str.back() == '\0')
        gbk_str.pop_back();
    
    return gbk_str;
}