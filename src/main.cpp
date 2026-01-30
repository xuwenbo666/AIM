#include <opencv2/opencv.hpp>
#include "light_bar_detector.h"
#include "armor_matcher.h"
#include "number_recognizer.h"

int main() {
    cv::Mat img = cv::imread("test.jpg");
    if (img.empty()) return -1;

    LightBarDetector detector;
    ArmorMatcher matcher;
    NumberRecognizer recognizer;

    auto lights = detector.detect(img);
    auto armors = matcher.match(lights);

    for (auto& armor : armors) {
        cv::Point2f pts[4];
        armor.points(pts);
        for (int i = 0; i < 4; i++) {
            cv::line(img, pts[i], pts[(i + 1) % 4],
                    cv::Scalar(0, 0, 255), 2);
        }
    }


    for (auto& light : lights) {
        cv::Point2f pts[4];
        light.points(pts);
        for (int i = 0; i < 4; i++) {
            cv::line(img, pts[i], pts[(i + 1) % 4],
                     cv::Scalar(0, 255, 0), 2);
        }
    }

    cv::imshow("lights", img);
    cv::waitKey(0);


    return 0;
}
