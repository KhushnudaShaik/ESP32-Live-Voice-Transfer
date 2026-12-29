# ESP32 Live Voice Transfer Using I2S

\<p align="center">
&#x20; \<b>Real-Time Voice Capture and Playback Using ESP32\</b>
\</p>

\<p align="center">
&#x20; \<img src="[https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge&logo=espressif](https://img.shields.io/badge/Platform-ESP32-red?style=for-the-badge\&logo=espressif)" />
&#x20; \<img src="[https://img.shields.io/badge/Language-Embedded%20C%2B%2B-blue?style=for-the-badge&logo=cplusplus](https://img.shields.io/badge/Language-Embedded%20C%2B%2B-blue?style=for-the-badge\&logo=cplusplus)" />
&#x20; \<img src="[https://img.shields.io/badge/Protocol-I2S-green?style=for-the-badge](https://img.shields.io/badge/Protocol-I2S-green?style=for-the-badge)" />
&#x20; \<img src="[https://img.shields.io/badge/IDE-Arduino%20IDE-blue?style=for-the-badge&logo=arduino](https://img.shields.io/badge/IDE-Arduino%20IDE-blue?style=for-the-badge\&logo=arduino)" />
\</p>

---

## 📌 Project Overview

This project implements a real-time voice capture and playback system using an **ESP32 DevKit V1**, an **INMP441 I2S digital microphone**, and a **MAX98357A I2S Class-D audio amplifier**.

The INMP441 microphone captures surrounding audio and converts it into digital samples. The ESP32 receives the samples through its I2S input interface, processes the audio data, and transmits it through a separate I2S output interface to the MAX98357A amplifier. The amplifier drives a connected loudspeaker to reproduce the captured voice.

This project demonstrates practical implementation of I2S digital communication, audio sampling, real-time signal processing, and hardware-software integration using an ESP32 microcontroller.

## 🎯 Project Objectives

- Interface an I2S-compatible digital microphone with ESP32.
- Configure independent I2S interfaces for audio input and output.
- Capture and transmit audio samples in real time.
- Perform basic digital audio processing and amplitude adjustment.
- Interface a Class-D audio amplifier with a loudspeaker.
- Understand real-time audio communication in embedded systems.

## 🛠️ Hardware Requirements

| Component       | Description                 |
| --------------- | --------------------------- |
| ESP32 DevKit V1 | Main microcontroller        |
| INMP441         | I2S digital MEMS microphone |
| MAX98357A       | I2S Class-D audio amplifier |
| Loudspeaker     | Audio output                |
| Jumper wires    | Hardware connections        |
| USB cable       | Programming and power       |

## 💻 Software Requirements

- Arduino IDE
- ESP32 Arduino Core 3.x
- Embedded C/C++
- ESP32 I2S library (`ESP_I2S.h`)

## 🔌 Hardware Connections

### 1. INMP441 Microphone – ESP32

| INMP441 Pin | ESP32 GPIO |
| ----------- | ---------- |
| VDD         | 3.3V       |
| GND         | GND        |
| SCK         | GPIO 26    |
| WS          | GPIO 25    |
| SD          | GPIO 33    |
| L/R         | GND        |

### 2. MAX98357A Amplifier – ESP32

| MAX98357A Pin | ESP32 GPIO |
| ------------- | ---------- |
| VIN           | 5V         |
| GND           | GND        |
| BCLK          | GPIO 14    |
| LRC           | GPIO 27    |
| DIN           | GPIO 22    |

### 3. Speaker – MAX98357A

| Amplifier Pin | Speaker Connection |
| ------------- | ------------------ |
| SPK+          | Speaker positive   |
| SPK-          | Speaker negative   |

**Important Hardware Notes:**

- Connect all module grounds together.
- Power the INMP441 microphone using 3.3V.
- Ensure the amplifier receives a suitable power supply.
- Never connect either speaker output terminal to ESP32 GND.
- Keep microphone and speaker physically separated to reduce acoustic feedback.

## 📷 Hardware Setup

The physical hardware setup consists of the ESP32 DevKit V1, INMP441 microphone, MAX98357A amplifier, and loudspeaker.

Add your actual hardware photograph here:

```markdown
![ESP32 Voice Transfer Hardware](docs/project_setup.jpg)
```

## 🔄 System Architecture

```text
       INMP441 Microphone
               |
               | I2S Input
               |
               v
          ESP32 DevKit
               |
        Audio Processing
       (Sample Conversion
         and Gain Control)
               |
               | I2S Output
               |
               v
       MAX98357A Amplifier
               |
               v
            Speaker
```

## ⚙️ Working Principle

The system operates through the following stages:

1. **Voice Capture:** The INMP441 microphone captures surrounding sound.
2. **Digital Audio Conversion:** The microphone provides digital audio samples through the I2S protocol.
3. **Audio Reception:** The ESP32 receives the digital samples through its I2S input interface.
4. **Audio Processing:** The ESP32 converts the received samples into a suitable 16-bit audio format and adjusts the signal amplitude.
5. **Audio Transmission:** The processed audio samples are transmitted through a second I2S interface.
6. **Audio Amplification:** The MAX98357A receives the digital audio stream and converts it into an amplified speaker output.
7. **Voice Playback:** The connected loudspeaker reproduces the captured voice.

## 📊 Audio Configuration

| Parameter                 | Configuration     |
| ------------------------- | ----------------- |
| Sampling Rate             | 16 kHz            |
| Microphone I2S Slot Width | 32-bit            |
| Amplifier I2S Data Width  | 16-bit            |
| Microphone Channel        | Mono              |
| Amplifier Output          | Stereo-compatible |
| Communication Protocol    | I2S               |
| Processing Platform       | ESP32             |

*Note: The actual I2S slot, channel and sample configurations should match the final firmware implementation.*

## 🚀 Implementation

The project uses two independent I2S interfaces:

**I2S Input**

- Receives digital audio from the INMP441 microphone.
- Reads audio samples continuously.
- Provides digital audio data to the processing stage.

**I2S Output**

- Receives processed audio samples from the ESP32.
- Transmits the samples to the MAX98357A amplifier.
- Drives the connected loudspeaker.

The ESP32 continuously reads microphone samples, adjusts their amplitude, converts them into a suitable output format, and transmits the processed audio data for playback.

## 🔧 Installation and Execution

### Step 1: Install Arduino IDE

Download and install Arduino IDE:

[https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)

### Step 2: Configure ESP32 Board Support

1. Open Arduino IDE.
2. Navigate to Boards Manager.
3. Search for ESP32.
4. Install the Espressif ESP32 board package.
5. Select ESP32 Dev Module.

### Step 3: Connect Hardware

Connect the INMP441 microphone and MAX98357A amplifier according to the circuit connection tables provided above.

### Step 4: Open the Project

Open the Arduino source file:

`src/ESP32_Voice_Transfer.ino`

### Step 5: Configure the Board

- Board: ESP32 Dev Module
- Select the appropriate COM port.
- Verify the ESP32 Arduino Core version.
- Ensure the `ESP_I2S.h` library is available.

### Step 6: Upload and Test

1. Connect ESP32 to your computer through USB.
2. Compile the program.
3. Upload the firmware.
4. Speak near the INMP441 microphone.
5. Observe the voice output through the connected loudspeaker.

## 📈 Project Results

The following results were achieved during hardware implementation:

- Successfully interfaced the INMP441 digital microphone with ESP32.
- Successfully tested the MAX98357A amplifier and loudspeaker.
- Established microphone-to-speaker audio transmission.
- Implemented basic audio sample conversion and software gain adjustment.
- Achieved audible voice playback through the loudspeaker.
- Explored practical challenges related to audio distortion and output volume.

## ⚠️ Troubleshooting

| Issue               | Possible Solution                                                |
| ------------------- | ---------------------------------------------------------------- |
| No microphone input | Check I2S connections and microphone power supply.               |
| No speaker output   | Verify amplifier connections, power and I2S configuration.       |
| Low audio volume    | Adjust software gain carefully and verify speaker compatibility. |
| Distorted audio     | Reduce gain and verify sample conversion and I2S settings.       |
| Compilation errors  | Check ESP32 board package version and `ESP_I2S.h` availability.  |
| Audio feedback      | Increase distance between microphone and speaker.                |

## 🔍 Current Limitations

- Audio quality depends on microphone placement and signal gain.
- Background noise can affect voice clarity.
- Acoustic feedback may occur when the microphone is close to the speaker.
- Audio latency depends on buffering and processing configuration.
- The current implementation focuses on basic voice capture and playback rather than advanced audio filtering.

## 🔮 Future Improvements

- Implement digital noise reduction.
- Improve audio clarity and reduce distortion.
- Optimize audio buffering and real-time latency.
- Add adjustable digital volume control.
- Implement echo cancellation and feedback reduction.
- Explore wireless audio transmission using ESP32 connectivity.

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

- ESP32 microcontroller programming.
- I2S digital communication.
- Digital MEMS microphone interfacing.
- Class-D audio amplifier interfacing.
- Real-time digital audio processing.
- Audio sampling and amplitude adjustment.
- Hardware-software integration.
- Embedded system debugging and testing.

## 📁 Repository Structure

```text
ESP32-Live-Voice-Transfer-I2S/
│
├── README.md
│
├── src/
│   └── ESP32_Voice_Transfer.ino
│
├── project_setup.webp
│
└── circuit_diagram.png
```

## 👩‍💻 Author

**Khushnuda Shaik**

B.Tech – Electronics and Communication Engineering

**Areas of Interest:** Embedded Systems | Microcontrollers | IoT | Intelligent Embedded Applications

---

\<p align="center">   \<b>ESP32 Live Voice Transfer Using I2S\</b>\<br>   Designed and implemented using ESP32 DevKit V1 \</p>

\<p align="center">   \<i>Exploring real-time audio communication through embedded systems.\</i> \</p>
