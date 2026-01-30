#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

class LightBarDetector {
public:
    LightBarDetector();

    // 输入一帧图像，输出灯条
    std::vector<cv::RotatedRect> detect(const cv::Mat& frame);

private:
    int binary_threshold_;
};
