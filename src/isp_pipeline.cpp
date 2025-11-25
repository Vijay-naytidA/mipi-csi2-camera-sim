#include "isp_pipeline.hpp"

cv::Mat demosaic(const cv::Mat& bayer) {
    cv::Mat rgb;
    cv::demosaicing(bayer, rgb, cv::COLOR_BayerRG2BGR);
    return rgb;
}

// Simple gray-world AWB
cv::Mat applyAWB(const cv::Mat& rgb) {
    cv::Scalar avg = cv::mean(rgb);

    double avgGray = (avg[0] + avg[1] + avg[2]) / 3.0;

    double gainB = avgGray / avg[0];
    double gainG = avgGray / avg[1];
    double gainR = avgGray / avg[2];

    cv::Mat out;
    rgb.convertTo(out, -1, 1.0); // clone

    for (int y = 0; y < out.rows; ++y) {
        for (int x = 0; x < out.cols; ++x) {
            cv::Vec3b& px = out.at<cv::Vec3b>(y, x);
            px[0] = cv::saturate_cast<uchar>(px[0] * gainB);
            px[1] = cv::saturate_cast<uchar>(px[1] * gainG);
            px[2] = cv::saturate_cast<uchar>(px[2] * gainR);
        }
    }
    return out;
}

// Simple auto-exposure based on histogram stretching
cv::Mat applyExposure(const cv::Mat& rgb) {
    cv::Mat ycbcr;
    cv::cvtColor(rgb, ycbcr, cv::COLOR_BGR2YCrCb);

    std::vector<cv::Mat> channels;
    cv::split(ycbcr, channels);

    double minVal, maxVal;
    cv::minMaxLoc(channels[0], &minVal, &maxVal);

    cv::Mat yAdj;
    channels[0].convertTo(yAdj, -1, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));

    channels[0] = yAdj;
    cv::merge(channels, ycbcr);

    cv::Mat out;
    cv::cvtColor(ycbcr, out, cv::COLOR_YCrCb2BGR);
    return out;
}

cv::Mat applyGamma(const cv::Mat& rgb, float gamma) {
    cv::Mat lut(1, 256, CV_8UC1);
    float invGamma = 1.0f / gamma;

    for (int i = 0; i < 256; ++i) {
        lut.at<uchar>(i) = cv::saturate_cast<uchar>(pow(i / 255.0f, invGamma) * 255.0f);
    }

    cv::Mat out;
    cv::LUT(rgb, lut, out);
    return out;
}

// Full ISP pipeline
cv::Mat processISP(const cv::Mat& bayer) {
    cv::Mat rgb = demosaic(bayer);
    rgb = applyAWB(rgb);
    rgb = applyExposure(rgb);
    rgb = applyGamma(rgb, 2.2f);
    return rgb;
}

