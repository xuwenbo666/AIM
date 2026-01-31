#include "light_bar_detector.h"
#include <opencv2/imgproc.hpp>

LightBarDetector::LightBarDetector()
    : binary_threshold_(150) {}

std::vector<cv::RotatedRect>
LightBarDetector::detect(const cv::Mat& frame) {
    std::vector<cv::RotatedRect> light_bars;

    if (frame.empty()) return light_bars;

    // 1. 转灰度
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    // 2. 二值化
    cv::Mat binary;
    cv::threshold(gray, binary, binary_threshold_, 255, cv::THRESH_BINARY);

    // 3. 查找轮廓
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 4. 轮廓筛选 + RotatedRect
    for (const auto& contour : contours) {
        if (contour.size() < 5) continue;

        double area = cv::contourArea(contour);
        if (area < 50) continue;

        cv::RotatedRect rect = cv::minAreaRect(contour);

        float w = rect.size.width;
        float h = rect.size.height;
        float ratio = std::max(w, h) / std::min(w, h);

        // 灯条一般是“细长”的
        if (ratio < 2.0) continue;//但是要舍去太过细长的
        if (ratio > 6.0) continue;
        light_bars.push_back(rect);
    }

    return light_bars;
}
