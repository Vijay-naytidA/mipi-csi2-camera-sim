#pragma once
#include <vector>
#include <opencv2/opencv.hpp>
#include "mipi_packetizer.hpp"

// Converts RAW10 payload back into 8-bit Bayer row
std::vector<uint8_t> unpackRAW10(const std::vector<uint8_t>& payload);

// Rebuilds a full Bayer frame from packets
cv::Mat depacketizeFrame(const std::vector<LongPacket>& packets, int width, int height);

