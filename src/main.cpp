#include <opencv2/opencv.hpp>
#include <iostream>

#include "light_bar_detector.h"
#include "armor_matcher.h"
#include "number_recognizer.h"

int main() {
    // ===============================
    // 1. 读取测试图片
    // ===============================
    cv::Mat img = cv::imread("test.jpg");
    if (img.empty()) {
        std::cerr << "Failed to load image!" << std::endl;
        return -1;
    }

    // ===============================
    // 2. 创建模块
    // ===============================
    LightBarDetector detector;
    ArmorMatcher matcher;
    NumberRecognizer recognizer;  // 先占位，暂时不用

    // ===============================
    // 3. 灯条检测
    // ===============================
    auto lights = detector.detect(img);

    // 可视化灯条（绿色）
    for (const auto& light : lights) {
        cv::Point2f pts[4];
        light.points(pts);
        for (int i = 0; i < 4; ++i) {
            cv::line(img,
                     pts[i],
                     pts[(i + 1) % 4],
                     cv::Scalar(0, 255, 0),
                     2);
        }
    }

    // ===============================
    // 4. 装甲板匹配（对角线法）
    // ===============================
    auto armors = matcher.match(lights);

    // ===============================
    // 5. 可视化装甲板
    // ===============================
    for (size_t i = 0; i < armors.size(); ++i) {
        const auto& armor = armors[i];

        // 画红色装甲板轮廓
        cv::Point2f pts[4];
        armor.points(pts);
        for (int k = 0; k < 4; ++k) {
            cv::line(img,
                     pts[k],
                     pts[(k + 1) % 4],
                     cv::Scalar(0, 0, 255),
                     2);
            int num = recognizer.recognize(img, armor);
        if (num != -1) {//在这里改显示数字的参数
            cv::putText(img,
                        std::to_string(num),
                        armor.center,
                        cv::FONT_HERSHEY_SIMPLEX,
                        1.2,
                        cv::Scalar(0, 255, 255),
                        1.2);
        }

        }

        // 装甲板中心点（蓝色）
        cv::circle(img, armor.center, 3, cv::Scalar(255, 0, 0), -1);

        // 标 index，方便调试
        cv::putText(img,
                    std::to_string(i),
                    armor.center,
                    cv::FONT_HERSHEY_SIMPLEX,
                    0.5,
                    cv::Scalar(255, 0, 0),
                    1);

        // ===============================
        // 6. 数字 ROI 预览（为后续识别准备）
        // ===============================
        cv::Rect roi = armor.boundingRect();
        int expand_x = static_cast<int>(roi.width * 0.03);
        int expand_y = static_cast<int>(roi.height * 0.4);
                
        roi.x -= expand_x;
        roi.y -= expand_y;
        roi.width  += 2 * expand_x;
        roi.height += 2 * expand_y;
                
        roi &= cv::Rect(0, 0, img.cols, img.rows);
        if (roi.area() > 0) {
            cv::rectangle(img, roi, cv::Scalar(255, 255, 0), 1);
        }
    }

    // ===============================
    // 7. 显示结果
    // ===============================
    cv::imshow("result", img);
    cv::waitKey(0);

    return 0;
}
