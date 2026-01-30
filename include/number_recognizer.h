#pragma once
#include <opencv2/opencv.hpp>

class NumberRecognizer {
public:
    NumberRecognizer();

    // 输入装甲板 ROI，输出数字编号
    int recognize(const cv::Mat& armor_roi);
};
