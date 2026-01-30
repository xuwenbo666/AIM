#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

class ArmorMatcher {
public:
    ArmorMatcher();

    // 输入灯条，输出装甲板
    std::vector<cv::RotatedRect> match(
        const std::vector<cv::RotatedRect>& light_bars
    );
};
