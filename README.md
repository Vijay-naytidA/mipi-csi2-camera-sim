# Real-Time MIPI CSI-2 Camera Pipeline Simulator (C++ / OpenCV / RTOS-style)

This project implements a **complete real-time camera processing pipeline** in C++, simulating how actual **MIPI CSI-2 image sensors** communicate with embedded SoCs.

It includes:
- RAW Bayer sensor simulation  
- MIPI CSI-2 transmitter (TX) simulation  
- MIPI CSI-2 receiver (RX) depacketization  
- RAW10 packing/unpacking  
- Full ISP pipeline (demosaic, AWB, AE, gamma)  
- RTOS-style multi-threaded scheduling  
- Real-time processing at ~30 FPS  

The entire system runs **on a standard laptop webcam** using OpenCV — no external hardware required — but models the exact stages of modern embedded camera subsystems used in phones, robots, drones, and industrial vision systems.

---

## ⭐ Features

### ✔ **1. RAW Sensor Simulation**
Converts RGB webcam frames into RGGB Bayer CFA
(8-bit RAW), mimicking CMOS sensor output.

### ✔ **2. MIPI CSI-2 Transmitter**
Implements:
- RAW10 line packing  
- Short packets (FS, FE, LS, LE)  
- Long packets with RAW10 payload  
- Line-by-line streaming  
- Virtual channel fields  

Data type: **0x2A (RAW10)**  
This models a real MIPI CSI-2 sensor output.

### ✔ **3. MIPI CSI-2 Receiver**
Reconstructs full Bayer frames by:
- Parsing short packets  
- Extracting long packets  
- Unpacking RAW10  
- Assembling rows  

Produces a correct RAW Bayer image identical to TX input.

### ✔ **4. ISP (Image Signal Processor)**
Includes:
- Demosaicing (Bayer → RGB)
- Auto White Balance (Gray-world)
- Auto Exposure (Histogram stretch)
- Gamma correction

This simulates the core of embedded ISPs found in Qualcomm, NVIDIA, Intel and e-con Systems camera pipelines.

### ✔ **5. RTOS-Style Task Scheduling**
Implements an embedded-style multi-threaded pipeline:

CaptureTask → Bayer Queue →PacketizerTask → Packet Queue →DepacketizerTask → Reconstructed Queue →ISPTask → Final Queue →DisplayTask → Screen


Each stage uses **bounded thread-safe queues**, modeling producer/consumer behavior, buffer limits, latency, and real-time constraints.

---

## ⭐ Motivation

This project was built to understand:
- How camera sensors generate RAW data  
- How MIPI CSI-2 transports image data  
- How ISPs reconstruct clean RGB images  
- How embedded systems process streams in real-time  
- How RTOS-like scheduling coordinates camera pipelines  

It is especially relevant for companies such as:
- e-con Systems  
- Qualcomm  
- NVIDIA Jetson  
- Celestica  
- Texas Instruments  
- Any embedded vision / camera ISP company  

---

## ⭐ Build & Run Instructions (Windows + Visual Studio)

### Requirements
- Visual Studio 2022  
- OpenCV for Windows (prebuilt, latest 4.x)  
- A laptop webcam  

### Steps
1. Clone repository  
2. Install OpenCV (copy `opencv_world4xx.dll` to `x64/Debug/`)  
3. Configure project:
   - Include dirs → `opencv/build/include`
   - Lib dirs → `opencv/build/x64/vc16/lib`
   - Link → `opencv_world4xxd.lib` (Debug)  
4. Build & Run  

You should see:
- Real-time processed video  
- Correct colors  
- Stable framerate  
- Full simulated camera pipeline  

---

## ⭐ File Descriptions

### `/include/`
Header files for modular components.

### `/src/`
All implementation files.

### `main.cpp`
Launches the 5-thread RTOS pipeline.

### `bayer_converter.*`
Converts RGB → Bayer RAW (sensor simulation).

### `mipi_packetizer.*`
RAW10 packing + CSI-2 short/long packet creation.

### `mipi_depacketizer.*`
Reconstructs Bayer frames from packet stream.

### `isp_pipeline.*`
Runs the ISP: demosaic → AWB → AE → gamma.

### `thread_safe_queue.*`
Implements a bounded blocking queue (RTOS-like).

---

## ⭐ Example Output (Conceptual)

Original Webcam → RAW Bayer → RAW10 → CSI-2 Packets → CSI-2 RX → RAW Bayer → ISP → Final RGB Image


The output window:  
**"Final Processed Image (RTOS Pipeline)"**  
shows the end-to-end pipeline result.

---

## ⭐ Future Improvements
- RAW12 and RAW14 support  
- Simulated D-PHY timing  
- Real 10-bit demosaic  
- GPU ISP acceleration (CUDA/OpenCL)  
- JPEG/H.264 compression stage  
- Stereo camera sync simulation  


 
