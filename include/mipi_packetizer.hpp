#pragma once
#include <vector>
#include <cstdint>
#include <opencv2/opencv.hpp>

enum ShortPacketType {
    FS = 0x00,   // Frame Start
    FE = 0x01,   // Frame End
    LS = 0x02,   // Line Start
    LE = 0x03    // Line End
};

struct ShortPacket {
    uint8_t dataType;
    uint8_t vc;          // Virtual Channel
    uint16_t wc;         // Word Count (usually 0 for short packets)
};

struct LongPacket {
    uint8_t dataType;
    uint8_t vc;
    uint16_t wc;         // Size of payload
    std::vector<uint8_t> payload;
};

std::vector<LongPacket> packFrameToMIPI(const cv::Mat& bayer);

