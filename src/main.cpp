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
        int num = recognizer.recognize(img);
        (void)num;
    }

    return 0;
}
