# Hardware Pin Connections

## 1. Overview

This document describes the hardware interconnections of the ECG Signal Transmission Using Pulse Code Modulation (PCM) project.

The system uses:

- ESP32 development board (38-pin).
- One LM324 quad operational amplifier.
- Three ECG electrodes.
- A 9V battery.
- A DC-DC voltage converter.
- Resistors and capacitors for analog signal conditioning.

**Important:** This document distinguishes known connections from connections that require verification. The original perfboard schematic is unavailable, so the exact resistor network and LM324 amplifier topology cannot be reconstructed with certainty.

## 2. Overall Connection Architecture

```text
       ECG ELECTRODES
        RA  LA  RL
          |   |   |
          v   v   v
    LM324 ANALOG CIRCUIT
    (Signal Conditioning)
            |
            | Conditioned ECG Output
            v
       ESP32 GPIO34
            |
            v
      ADC CONVERSION
            |
            v
    DIGITAL PROCESSING
            |
            v
     WI-FI TRANSMISSION
            |
            v
      RECEIVING DASHBOARD


       9V BATTERY
            |
            v
     DC-DC CONVERTER
            |
            v
      REGULATED SUPPLY
```

## 3. ECG Electrode Connections

Three ECG electrodes are used for signal acquisition.

| Electrode | Identification | Intended Function |
|---|---|---|
| RA | Right Arm | ECG input electrode |
| LA | Left Arm | ECG input electrode |
| RL | Right Leg | Reference or common-mode electrode |

The electrodes are connected to the analog signal-conditioning circuit using clip wires.

A conventional three-electrode arrangement uses the voltage difference between RA and LA as the ECG measurement, with RL serving a reference or driven-reference function.

**Connection verification required:** The exact LM324 pins and resistor network receiving RA, LA and RL are not known. The RL connection must not be assumed to be simply circuit ground; its function depends on the actual circuit design.

## 4. LM324 Pin Connections

The LM324 is a 14-pin quad operational amplifier.

### 4.1 LM324 Pinout

| Pin Number | Pin Function |
|---:|---|
| 1 | Output 1 |
| 2 | Inverting Input 1 |
| 3 | Non-Inverting Input 1 |
| 4 | Positive Power Supply (VCC+) |
| 5 | Non-Inverting Input 2 |
| 6 | Inverting Input 2 |
| 7 | Output 2 |
| 8 | Output 3 |
| 9 | Non-Inverting Input 3 |
| 10 | Inverting Input 3 |
| 11 | Negative Power Supply (VCC−) |
| 12 | Non-Inverting Input 4 |
| 13 | Inverting Input 4 |
| 14 | Output 4 |

### 4.2 Power Connections

For a single-supply configuration, the standard supply connections are:

| LM324 Pin | Connection |
|---|---|
| Pin 4 | Positive regulated supply |
| Pin 11 | Circuit GND |

If the circuit uses a regulated 5V supply, pin 4 receives +5V and pin 11 connects to GND.

A suitable supply decoupling capacitor should be placed close to the IC.

### 4.3 Amplifier Signal Connections

The remaining LM324 pins are used by the amplifier stages.

Their exact connections depend on the implemented circuit topology.

The following information is not currently verified:

- Which amplifier stage receives RA.
- Which amplifier stage receives LA.
- How RL is connected.
- Which stages provide amplification or filtering.
- Which LM324 output is connected to the ESP32.
- The exact feedback resistor and capacitor connections.

These details should be confirmed before treating a reconstructed schematic as the actual circuit.

## 5. ESP32 Connections

The ESP32 is used for analog signal acquisition and wireless communication.

### 5.1 ADC Connection

| ESP32 Pin | Connected Component | Function |
|---|---|---|
| GPIO34 | Conditioned analog output from the LM324 circuit | Analog ECG input |
| GND | Analog circuit GND | Common reference |

GPIO34 is an input-only GPIO and supports ADC input.

The conditioned ECG signal must be biased and scaled so that its complete voltage range stays within the ESP32 ADC's permitted input range.

The ADC input must never receive a voltage outside the board's specified limits.

### 5.2 Digital Communication

The ESP32 uses its integrated Wi-Fi functionality to transmit digital data to the receiving interface.

No separate Wi-Fi communication module is required.

The exact PCM packet format and receiving connection depend on the firmware implementation.

## 6. Power Supply Connections

### 6.1 Battery Connection

The system uses a 9V battery as its portable power source.

| Battery Terminal | Connection |
|---|---|
| Positive (+) | DC-DC converter input positive |
| Negative (−) | DC-DC converter input negative |

### 6.2 DC-DC Converter

The converter regulates the battery voltage to the required circuit supply.

The exact converter type is unverified.

| Converter Terminal | Intended Connection |
|---|---|
| Input positive (IN+) | 9V battery positive |
| Input negative (IN−) | 9V battery negative |
| Output positive (OUT+) | Regulated positive supply |
| Output negative (OUT−) | Circuit GND |

The converter output voltage must be measured using a multimeter before connecting it to the circuit.

### 6.3 Power Distribution

The intended arrangement is a regulated supply for the LM324 and an appropriate power input for the ESP32.

If the converter is adjusted to 5V:

| Component | Intended Supply |
|---|---|
| LM324 Pin 4 | +5V |
| LM324 Pin 11 | GND |
| ESP32 | 5V input through the board's supported VIN/5V input, or its specified USB power input |
| ESP32 GND | Common circuit GND |

Do not connect the converter's 5V output directly to the ESP32 3.3V pin.

The actual power wiring must be checked against the converter and ESP32 board labels.

## 7. Resistor and Capacitor Connections

The analog signal-conditioning circuit uses resistors and capacitors.

Previously identified component values include:

| Component | Value |
|---|---|
| Resistor | 100 Ω |
| Resistor | 1 kΩ |
| Resistor | 10 kΩ |
| Resistor | 33 kΩ |
| Resistor | 47 kΩ |
| Resistor | 100 kΩ |
| Resistor | 1 MΩ |
| Capacitor | 10 µF |
| Capacitor | 100 µF |

Their exact pin-to-pin connections are currently unverified.

Possible circuit functions include:

- Amplifier feedback.
- Voltage biasing.
- Reference voltage generation.
- Signal filtering.
- Power-supply smoothing.

These are functional descriptions, not confirmed assignments of individual components.

## 8. Grounding and Electrical Reference

The ESP32 and analog signal-conditioning circuit require an appropriate common electrical reference.

For a conventional single-supply arrangement:

- LM324 negative supply connects to circuit GND.
- ESP32 GND connects to the circuit's reference ground.
- The regulated power supply negative terminal connects to circuit GND.

The electrode reference arrangement must be designed separately and must not be confused with the power-supply ground.

## 9. Connection Verification Table

| Connection | Status |
|---|---|
| LM324 pin 4 to positive supply | Standard single-supply connection; actual wiring to verify |
| LM324 pin 11 to GND | Standard single-supply connection; actual wiring to verify |
| Conditioned analog output to ESP32 GPIO34 | Previously used in project development |
| ESP32 GND to analog circuit GND | Required common reference; physical wiring to verify |
| 9V battery to DC-DC converter | Confirmed arrangement |
| Converter output voltage | Not verified |
| Converter output to LM324 | Exact wiring to verify |
| Converter output to ESP32 | Exact wiring to verify |
| RA electrode to LM324 circuit | Exact pin connection unverified |
| LA electrode to LM324 circuit | Exact pin connection unverified |
| RL electrode to LM324 circuit | Exact pin connection unverified |
| Resistor and capacitor network | Exact wiring unverified |

## 10. Electrical Safety

**This is an educational prototype, not a medical-grade ECG device.**

When electrodes are attached to a person:

1. Operate the system from its battery supply only.
2. Disconnect USB cables, chargers and other mains-connected equipment.
3. Do not connect a mains-powered oscilloscope or other grounded equipment to the body-connected circuit.
4. Verify the power supply and analog input voltages before use.
5. Do not use the prototype for diagnosis or medical decisions.

A battery-powered circuit alone does not establish medical electrical safety or patient isolation.

## 11. Notes for Future Circuit Verification

The following information is needed to produce a fully verified circuit schematic:

- LM324 pin-to-pin amplifier connections.
- Electrode input connections.
- Resistor and capacitor placement.
- Converter model and output voltage.
- ESP32 power-input connection.
- Exact analog output connection to GPIO34.

Until these details are verified, this document should be treated as a functional connection guide rather than a complete electrical schematic.