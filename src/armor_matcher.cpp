#include "armor_matcher.h"

#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <cmath>

ArmorMatcher::ArmorMatcher() {
    // 当前版本无可调参数
}

static float getRectAngle(const cv::RotatedRect& rect) {
    float angle = rect.angle;
    if (rect.size.width < rect.size.height) {
        angle += 90.0f;
    }
    return angle;
}

std::vector<cv::RotatedRect>
ArmorMatcher::match(const std::vector<cv::RotatedRect>& light_bars) {
    std::vector<cv::RotatedRect> armors;

    const int n = static_cast<int>(light_bars.size());
    if (n < 2) return armors;

    // 两两配对
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {

            const cv::RotatedRect& a = light_bars[i];
            const cv::RotatedRect& b = light_bars[j];

            // ===============================
            // 1. 角度一致性（平行性）
            // ===============================
            float angle_a = getRectAngle(a);
            float angle_b = getRectAngle(b);
            if (std::abs(angle_a - angle_b) > 15.0f) continue;

            // ===============================
            // 2. 高度一致性
            // ===============================
            float ha = std::max(a.size.width, a.size.height);
            float hb = std::max(b.size.width, b.size.height);
            float height_ratio = ha > hb ? ha / hb : hb / ha;
            if (height_ratio > 1.5f) continue;

            // ===============================
            // 3. 中心点基本约束
            // ===============================
            cv::Point2f ca = a.center;
            cv::Point2f cb = b.center;

            float dy = std::abs(ca.y - cb.y);
            if (dy > std::max(ha, hb) * 0.6f) continue;

            // ===============================
            // 4. 区分左右灯条
            // ===============================
            const cv::RotatedRect* left  = &a;
            const cv::RotatedRect* right = &b;

            if (ca.x > cb.x) {
                std::swap(left, right);
            }

            // ===============================
            // 5. 取灯条“内侧边”的两个角点
            // ===============================
            auto getInnerEdgePoints =
                [](const cv::RotatedRect& rect, bool is_left) {

                    cv::Point2f pts[4];
                    rect.points(pts);

                    // 按 x 坐标排序
                    std::sort(pts, pts + 4,
                        [](const cv::Point2f& p1, const cv::Point2f& p2) {
                            return p1.x < p2.x;
                        });

                    // 左灯条：取 x 最大的两个点
                    // 右灯条：取 x 最小的两个点
                    if (is_left) {
                        return std::vector<cv::Point2f>{pts[2], pts[3]};
                    } else {
                        return std::vector<cv::Point2f>{pts[0], pts[1]};
                    }
                };

            auto left_pts  = getInnerEdgePoints(*left,  true);
            auto right_pts = getInnerEdgePoints(*right, false);

            // ===============================
            // 6. 构造装甲板四个角点
            // ===============================
            std::vector<cv::Point2f> armor_pts = {
                left_pts[0],
                left_pts[1],
                right_pts[1],
                right_pts[0]
            };

            // ===============================
            // 7. 装甲板宽高比例约束
            // ===============================
            float width  = cv::norm(armor_pts[0] - armor_pts[3]);
            float height = (ha + hb) * 0.5f;

            float ratio = width / height;
            if (ratio < 0.5f || ratio > 4.0f) continue;

            // ===============================
            // 8. 生成装甲板 RotatedRect
            // ===============================
            cv::RotatedRect armor = cv::minAreaRect(armor_pts);
            armors.push_back(armor);
        }
    }

    return armors;
}
