#include "number_recognizer.h"

#include <opencv2/opencv.hpp>
#include <iostream>
#include <map>

NumberRecognizer::NumberRecognizer() {
    loadTemplates();
}

// ===============================
// 加载数字模板
// ===============================
void NumberRecognizer::loadTemplates() {
    const std::vector<int> numbers = {1, 2, 3, 4, 7};

    for (int num : numbers) {
        std::string path = "templates/" + std::to_string(num) + ".png";
        cv::Mat tpl = cv::imread(path, cv::IMREAD_GRAYSCALE);
        if (tpl.empty()) {
            std::cerr << "Failed to load template: " << path << std::endl;
            continue;
        }

        cv::resize(tpl, tpl, cv::Size(40, 60));
        templates_[num] = tpl;
    }
}

// ===============================
// 主识别接口
// ===============================
int NumberRecognizer::recognize(const cv::Mat& src,
                                const cv::RotatedRect& armor) {
    // 1. 裁剪 ROI
    cv::Rect roi = armor.boundingRect();

    // ===== 扩大 ROI =====
    int expand_x = static_cast<int>(roi.width * 0.03);
    int expand_y = static_cast<int>(roi.height * 0.4);

    roi.x -= expand_x;
    roi.y -= expand_y;
    roi.width  += 2 * expand_x;
    roi.height += 2 * expand_y;

    // 防止越界
    roi &= cv::Rect(0, 0, src.cols, src.rows);

    if (roi.area() <= 0) return -1;

        roi &= cv::Rect(0, 0, src.cols, src.rows);
        if (roi.area() <= 0) return -1;

    cv::Mat roi_img = src(roi).clone();

    // 2. 灰度化
    cv::Mat gray;
    cv::cvtColor(roi_img, gray, cv::COLOR_BGR2GRAY);

    // 3. 二值化（自适应，鲁棒）
    cv::Mat bin;
    cv::adaptiveThreshold(
        gray, bin,
        255,
        cv::ADAPTIVE_THRESH_MEAN_C,
        cv::THRESH_BINARY_INV,
        11, 5
    );

    // 4. Resize 到统一大小
    cv::resize(bin, bin, cv::Size(40, 60));

    // 5. 模板匹配
    int best_num = -1;
    double best_score = -1.0;

    for (const auto& kv : templates_) {
        int num = kv.first;
        const cv::Mat& tpl = kv.second;

        cv::Mat result;
        cv::matchTemplate(bin, tpl, result, cv::TM_CCOEFF_NORMED);

        double minVal, maxVal;
        cv::minMaxLoc(result, &minVal, &maxVal);

        if (maxVal > best_score) {
            best_score = maxVal;
            best_num = num;
        }
    }

    // 6. 简单置信度判断
    /*if (best_score < 0.4) {
        return -1;
    }*/

    return best_num;
}
