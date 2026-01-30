#include "armor_matcher.h"

#include <cmath>
#include <algorithm>

ArmorMatcher::ArmorMatcher() {
    // 暂时无参数
}

std::vector<cv::RotatedRect>
ArmorMatcher::match(const std::vector<cv::RotatedRect>& light_bars) {
    std::vector<cv::RotatedRect> armors;

    const int n = static_cast<int>(light_bars.size());

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            const auto& left = light_bars[i];
            const auto& right = light_bars[j];

            // ---------- 1. 角度一致性 ----------
            float angle_diff = std::abs(left.angle - right.angle);
            if (angle_diff > 15.0f) continue;

            // ---------- 2. 高度一致性 ----------
            float h1 = std::max(left.size.width, left.size.height);
            float h2 = std::max(right.size.width, right.size.height);
            float height_ratio = h1 > h2 ? h1 / h2 : h2 / h1;
            if (height_ratio > 1.5f) continue;

            // ---------- 3. 中心点距离 ----------
            cv::Point2f p1 = left.center;
            cv::Point2f p2 = right.center;

            float dx = std::abs(p1.x - p2.x);
            float dy = std::abs(p1.y - p2.y);

            // 灯条不应该上下差太多
            if (dy > std::max(h1, h2) * 0.5f) continue;

            // ---------- 4. 间距比例 ----------
            float avg_height = (h1 + h2) * 0.5f;
            float spacing_ratio = dx / avg_height;

            // 经验范围：小装甲 ~ 1.0，大装甲 ~ 2.5
            if (spacing_ratio < 0.5f || spacing_ratio > 3.0f) continue;

            // ---------- 5. 生成装甲板 ----------
            cv::Point2f center = (p1 + p2) * 0.5f;
            float width = dx;
            float height = avg_height;

            float angle = (left.angle + right.angle) * 0.5f;

            cv::RotatedRect armor(center, cv::Size2f(width, height), angle);
            armors.push_back(armor);
        }
    }

    return armors;
}
