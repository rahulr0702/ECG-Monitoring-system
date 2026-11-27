# ECG Signal Transmission Using Pulse Code Modulation (PCM)

## 1. Project Overview

This project demonstrates the acquisition and wireless transmission of an Electrocardiogram (ECG) signal using Pulse Code Modulation (PCM).

The system captures the electrical activity of the heart through ECG electrodes, conditions the weak analog signal using an LM324 operational amplifier circuit, and samples it using an ESP32 microcontroller.

The sampled signal is quantized and encoded into digital data using PCM. The encoded data is transmitted wirelessly over Wi-Fi to a receiver, where it is decoded and reconstructed for real-time visualization through a web-based dashboard.

This project demonstrates fundamental concepts of Analog and Digital Communication through a practical biomedical application.

## 2. Project Objectives

- Acquire an ECG signal using electrodes and an analog front-end circuit.
- Condition the weak ECG signal for microcontroller processing.
- Sample and quantize the analog signal using the ESP32 ADC.
- Implement Pulse Code Modulation (PCM) encoding.
- Transmit encoded ECG data wirelessly using Wi-Fi.
- Decode and reconstruct the received signal.
- Visualize the transmitted ECG waveform through a web dashboard.

## 3. System Architecture

```text
      ECG Electrodes
            |
            v
   Analog Signal Conditioning
         (LM324)
            |
            v
      ESP32 ADC Sampling
            |
            v
       Quantization
            |
            v
       PCM Encoding
            |
            v
    Wireless Transmission
          (Wi-Fi)
            |
            v
       PCM Decoding
            |
            v
    Signal Reconstruction
            |
            v
      Web Dashboard
```

## 4. Hardware Requirements

| Component | Purpose |
|---|---|
| ESP32 Development Board | Signal sampling, PCM processing and wireless transmission |
| LM324 Op-Amp IC | Analog signal conditioning |
| ECG Electrodes | ECG signal acquisition |
| Resistors | Gain and biasing networks |
| Capacitors | Filtering and signal conditioning |
| Breadboard / Perfboard | Circuit assembly |
| Jumper Wires | Electrical connections |
| Power Supply | Circuit power |

## 5. Software Requirements

- Arduino IDE
- ESP32 Board Package
- Embedded C/C++ (Arduino framework)
- HTML, CSS and JavaScript (for the web dashboard)
- Web browser

## 6. Communication Concepts Implemented

### 6.1 Signal Sampling

The continuous-time ECG signal is converted into discrete-time samples using the ESP32 ADC.

According to the Nyquist sampling theorem, the sampling frequency should be at least twice the highest frequency component of the signal.

### 6.2 Quantization

The sampled signal is mapped to a finite number of discrete amplitude levels.

Quantization introduces a small difference between the original sample and its quantized representation, known as quantization error.

### 6.3 Pulse Code Modulation (PCM)

PCM converts sampled and quantized signal values into binary codewords for digital transmission.

The three main stages are:

1. Sampling
2. Quantization
3. Encoding

### 6.4 Wireless Digital Transmission

The encoded digital data is transmitted from the ESP32 to the receiving interface using Wi-Fi.

### 6.5 Decoding and Reconstruction

At the receiver, the transmitted PCM data is decoded into quantized sample values and used to reconstruct an approximation of the original ECG waveform.

## 7. Working Principle

1. ECG electrodes capture the electrical activity of the heart.
2. The LM324 circuit conditions the acquired analog signal.
3. The ESP32 ADC samples the conditioned signal.
4. The sampled values are quantized into digital levels.
5. PCM encoding converts the quantized values into binary data.
6. The encoded data is transmitted wirelessly through Wi-Fi.
7. The receiver decodes the received PCM data.
8. The reconstructed signal is displayed on the web dashboard.

## 8. Expected Output

- Acquisition of an ECG signal.
- Conversion of analog samples into digital values.
- PCM encoding and wireless data transmission.
- Decoding and reconstruction of the received signal.
- Real-time waveform visualization.

## 9. Applications

- Remote health monitoring systems.
- Wireless biomedical signal transmission.
- Wearable ECG monitoring devices.
- Telemedicine applications.
- Digital communication system demonstrations.

## 10. Future Improvements

- Implement more advanced digital modulation techniques such as ASK, FSK and PSK.
- Improve noise reduction using digital filters.
- Implement error detection and correction.
- Optimize transmission speed and bandwidth.
- Develop a portable wearable ECG monitoring device.
- Improve signal quality and reconstruction accuracy.

## 11. Academic Relevance

This project demonstrates the practical application of Analog and Digital Communication concepts, including:

- Analog signal acquisition
- Sampling theorem
- Quantization
- Pulse Code Modulation (PCM)
- Digital data transmission
- Decoding and signal reconstruction

## 12. Disclaimer

This project is developed for educational and communication-system demonstration purposes. It is not a certified medical device and should not be used for clinical diagnosis or medical decision-making.
