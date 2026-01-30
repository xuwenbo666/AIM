#include "armor_matcher.h"

ArmorMatcher::ArmorMatcher() {
    // 构造函数，暂时不需要做任何事
}

std::vector<cv::RotatedRect>
ArmorMatcher::match(const std::vector<cv::RotatedRect>& light_bars) {
    // 目前先不做灯条配对，直接返回空结果
    std::vector<cv::RotatedRect> armors;
    return armors;
}
