#include "bayer_converter.hpp"

cv::Mat convertRGBtoBayer(const cv::Mat& rgb, BayerPattern pattern) {
    cv::Mat bayer(rgb.rows, rgb.cols, CV_8UC1);

    for (int y = 0; y < rgb.rows; ++y) {
        for (int x = 0; x < rgb.cols; ++x) {

            const cv::Vec3b& pixel = rgb.at<cv::Vec3b>(y, x);
            uint8_t R = pixel[2];
            uint8_t G = pixel[1];
            uint8_t B = pixel[0];

            switch (pattern) {
            case BAYER_RGGB:
                if (y % 2 == 0) {
                    if (x % 2 == 0) bayer.at<uint8_t>(y, x) = R; // R
                    else             bayer.at<uint8_t>(y, x) = G; // G
                }
                else {
                    if (x % 2 == 0) bayer.at<uint8_t>(y, x) = G; // G
                    else             bayer.at<uint8_t>(y, x) = B; // B
                }
                break;

                // You can add other patterns, but RGGB is enough for now
            }
        }
    }
    return bayer;
}
