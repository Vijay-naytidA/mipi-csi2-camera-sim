#include "mipi_packetizer.hpp"

static std::vector<uint8_t> packRAW10Line(const uint8_t* row, int width) {
    std::vector<uint8_t> out;
    out.reserve((width * 10) / 8);

    for (int x = 0; x < width; x += 4) {
        uint8_t p0 = row[x];
        uint8_t p1 = row[x + 1];
        uint8_t p2 = row[x + 2];
        uint8_t p3 = row[x + 3];

        // Upper 8 bits
        out.push_back(p0);
        out.push_back(p1);
        out.push_back(p2);
        out.push_back(p3);

        // Lower 2 bits packed together
        uint8_t lower =
            ((p0 & 0x03)) |
            ((p1 & 0x03) << 2) |
            ((p2 & 0x03) << 4) |
            ((p3 & 0x03) << 6);

        out.push_back(lower);
    }

    return out;
}
std::vector<LongPacket> packFrameToMIPI(const cv::Mat& bayer) {

    std::vector<LongPacket> packets;

    int rows = bayer.rows;
    int cols = bayer.cols;
    const int vc = 0; // Virtual channel 0

    // Frame Start (short packet)
    packets.push_back({ FS, vc, 0, {} });

    for (int y = 0; y < rows; ++y) {
        // Line Start
        packets.push_back({ LS, vc, 0, {} });

        // Pack line into RAW10 long packet
        const uint8_t* rowPtr = bayer.ptr<uint8_t>(y);
        std::vector<uint8_t> packed = packRAW10Line(rowPtr, cols);

        LongPacket lp;
        lp.dataType = 0x2A; // RAW10 data type defined by MIPI
        lp.vc = vc;
        lp.wc = packed.size();
        lp.payload = packed;

        packets.push_back(lp);

        // Line End
        packets.push_back({ LE, vc, 0, {} });
    }

    // Frame End
    packets.push_back({ FE, vc, 0, {} });

    return packets;
}

