#pragma once
#include <opencv2/opencv.hpp>

cv::Mat demosaic(const cv::Mat& bayer);
cv::Mat applyAWB(const cv::Mat& rgb);
cv::Mat applyExposure(const cv::Mat& rgb);
cv::Mat applyGamma(const cv::Mat& rgb, float gamma = 2.2f);
cv::Mat processISP(const cv::Mat& bayer);

