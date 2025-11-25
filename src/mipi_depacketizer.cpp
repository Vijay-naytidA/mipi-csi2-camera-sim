#include "mipi_depacketizer.hpp"

std::vector<uint8_t> unpackRAW10(const std::vector<uint8_t>& payload) {
    std::vector<uint8_t> out;
    out.reserve((payload.size() / 5) * 4);

    for (size_t i = 0; i < payload.size(); i += 5) {
        uint8_t b0 = payload[i + 0];
        uint8_t b1 = payload[i + 1];
        uint8_t b2 = payload[i + 2];
        uint8_t b3 = payload[i + 3];
        uint8_t b4 = payload[i + 4];

        // Upper 8 bits
        uint8_t p0 = b0;
        uint8_t p1 = b1;
        uint8_t p2 = b2;
        uint8_t p3 = b3;

        // Lower 2 bits (drop them or shift — keep 8-bit result)
        p0 = (p0 & 0xFF);
        p1 = (p1 & 0xFF);
        p2 = (p2 & 0xFF);
        p3 = (p3 & 0xFF);

        out.push_back(p0);
        out.push_back(p1);
        out.push_back(p2);
        out.push_back(p3);
    }

    return out;
}

cv::Mat depacketizeFrame(const std::vector<LongPacket>& packets, int width, int height) {

    cv::Mat bayer(height, width, CV_8UC1);
    int currentRow = 0;
    bool inFrame = false;

    for (const auto& p : packets) {

        // Short packet: Frame Start
        if (p.dataType == FS) {
            inFrame = true;
            currentRow = 0;
            continue;
        }

        // Short packet: Frame End
        if (p.dataType == FE) {
            break;
        }

        // Long packet: RAW10 pixel data
        if (p.dataType == 0x2A && inFrame) { // DT = RAW10
            std::vector<uint8_t> unpacked = unpackRAW10(p.payload);

            uint8_t* rowPtr = bayer.ptr<uint8_t>(currentRow);

            memcpy(rowPtr, unpacked.data(), width);
            currentRow++;
        }
    }

    return bayer;
}

