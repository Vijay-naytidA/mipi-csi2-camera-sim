#include <iostream>
#include <thread>
#include <atomic>

#include <opencv2/opencv.hpp>

#include "bayer_converter.hpp"
#include "mipi_packetizer.hpp"
#include "mipi_depacketizer.hpp"
#include "isp_pipeline.hpp"
#include "thread_safe_queue.hpp"

// ============================
//   TASK FUNCTIONS
// ============================

// Capture Task: Camera ? Bayer
void captureTask(cv::VideoCapture& cap,
    ThreadSafeQueue<cv::Mat>& bayerQueue,
    std::atomic<bool>& stopFlag)
{
    while (!stopFlag.load())
    {
        cv::Mat frame;
        cap >> frame;
        if (frame.empty()) break;

        cv::Mat bayer = convertRGBtoBayer(frame, BAYER_RGGB);
        bayerQueue.push(bayer);

        std::this_thread::sleep_for(std::chrono::milliseconds(33)); // ~30 FPS
    }
}


// Packetizer Task: Bayer ? MIPI Packets
void packetizerTask(ThreadSafeQueue<cv::Mat>& bayerQueue,
    ThreadSafeQueue<std::vector<LongPacket>>& packetQueue,
    std::atomic<bool>& stopFlag)
{
    while (!stopFlag.load())
    {
        cv::Mat bayer;
        if (!bayerQueue.pop(bayer)) break;

        auto packets = packFrameToMIPI(bayer);
        packetQueue.push(packets);
    }
}


// Depacketizer Task: MIPI Packets ? Reconstructed Bayer
void depacketizerTask(ThreadSafeQueue<std::vector<LongPacket>>& packetQueue,
    ThreadSafeQueue<cv::Mat>& reconstructedQueue,
    int width, int height,
    std::atomic<bool>& stopFlag)
{
    while (!stopFlag.load())
    {
        std::vector<LongPacket> packets;
        if (!packetQueue.pop(packets)) break;

        cv::Mat reconstructed = depacketizeFrame(packets, width, height);
        reconstructedQueue.push(reconstructed);
    }
}


// ISP Task: Bayer ? Processed RGB
void ispTask(ThreadSafeQueue<cv::Mat>& reconstructedQueue,
    ThreadSafeQueue<cv::Mat>& finalQueue,
    std::atomic<bool>& stopFlag)
{
    while (!stopFlag.load())
    {
        cv::Mat rec;
        if (!reconstructedQueue.pop(rec)) break;

        cv::Mat finalImg = processISP(rec);
        finalQueue.push(finalImg);
    }
}


// Display Task
void displayTask(ThreadSafeQueue<cv::Mat>& finalQueue,
    std::atomic<bool>& stopFlag)
{
    while (!stopFlag.load())
    {
        cv::Mat img;
        if (!finalQueue.pop(img)) break;

        cv::imshow("Final Processed Image (RTOS Pipeline)", img);

        if (cv::waitKey(1) == 27) // ESC
        {
            stopFlag.store(true);
            break;
        }
    }
}


// ============================
//   MAIN PIPELINE ENTRY
// ============================

int main()
{
    // Open camera
    cv::VideoCapture cap(0);
    if (!cap.isOpened())
    {
        std::cout << "Error: Could not open camera!" << std::endl;
        return -1;
    }

    int width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));

    // Thread-safe queues (bounded)
    ThreadSafeQueue<cv::Mat> bayerQueue(3);
    ThreadSafeQueue<std::vector<LongPacket>> packetQueue(3);
    ThreadSafeQueue<cv::Mat> reconstructedQueue(3);
    ThreadSafeQueue<cv::Mat> finalQueue(3);

    std::atomic<bool> stopFlag(false);

    // Start tasks
    std::thread tCapture(captureTask,
        std::ref(cap),
        std::ref(bayerQueue),
        std::ref(stopFlag));

    std::thread tPacket(packetizerTask,
        std::ref(bayerQueue),
        std::ref(packetQueue),
        std::ref(stopFlag));

    std::thread tDepacket(depacketizerTask,
        std::ref(packetQueue),
        std::ref(reconstructedQueue),
        width, height,
        std::ref(stopFlag));

    std::thread tISP(ispTask,
        std::ref(reconstructedQueue),
        std::ref(finalQueue),
        std::ref(stopFlag));

    std::thread tDisplay(displayTask,
        std::ref(finalQueue),
        std::ref(stopFlag));


    // Wait for threads to finish
    tDisplay.join();
    stopFlag.store(true);

    bayerQueue.stop();
    packetQueue.stop();
    reconstructedQueue.stop();
    finalQueue.stop();

    tCapture.join();
    tPacket.join();
    tDepacket.join();
    tISP.join();

    cap.release();
    cv::destroyAllWindows();

    return 0;
}

/*#include <iostream>
#include <opencv2/opencv.hpp>
#include "bayer_converter.hpp"
#include "mipi_packetizer.hpp"
#include "mipi_depacketizer.hpp"
#include "isp_pipeline.hpp"
#include <thread>
#include <atomic>
#include "thread_safe_queue.hpp"


int main() {
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cout << "Error: Camera not opened!" << std::endl;
        return -1;
    }

    while (true) {
        cv::Mat frame;
        cap >> frame;
        if (frame.empty()) break;

        cv::Mat bayer = convertRGBtoBayer(frame);

        auto packets = packFrameToMIPI(bayer);
        cv::Mat reconstructed = depacketizeFrame(packets, frame.cols, frame.rows);

        cv::Mat finalImage = processISP(reconstructed);

        cv::imshow("Original RGB", frame);
        cv::imshow("RAW Bayer Frame", bayer);
        cv::imshow("Reconstructed RAW", reconstructed);
        cv::imshow("Final Processed Image", finalImage);

        if (cv::waitKey(1) == 27) break;
    }


    return 0;
}*/
