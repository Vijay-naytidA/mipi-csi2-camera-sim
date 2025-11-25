#pragma once
#include <opencv2/opencv.hpp>

enum BayerPattern {
    BAYER_RGGB,
    BAYER_BGGR,
    BAYER_GRBG,
    BAYER_GBRG
};

cv::Mat convertRGBtoBayer(const cv::Mat& rgb, BayerPattern pattern = BAYER_RGGB);

