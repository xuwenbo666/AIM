#include "light_bar_detector.h"

LightBarDetector::LightBarDetector() : binary_threshold_(150) {}

std::vector<cv::RotatedRect>
LightBarDetector::detect(const cv::Mat& frame) {
    return {};
}
