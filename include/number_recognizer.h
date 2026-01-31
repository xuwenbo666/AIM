#pragma once

#include <opencv2/opencv.hpp>
#include <map>

class NumberRecognizer {
public:
    NumberRecognizer();

    int recognize(const cv::Mat& src,
                  const cv::RotatedRect& armor);

private:
    void loadTemplates();

    std::map<int, cv::Mat> templates_;
};
