# Hardware Components

## 1. Project Overview

This document lists the hardware components used in the ECG Signal Transmission Using Pulse Code Modulation (PCM) project.

The hardware system consists of an ECG signal acquisition section, an analog signal-conditioning circuit, an ESP32 microcontroller and a regulated power supply.

The ESP32 receives the conditioned analog ECG signal through its ADC input and is responsible for subsequent digital processing and wireless communication.

## 2. Components List

| No. | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | ESP32 Development Board (38-pin) | 1 | ADC sampling, digital processing and Wi-Fi communication |
| 2 | LM324 Quad Operational Amplifier IC | 1 | Analog ECG signal conditioning |
| 3 | ECG Electrodes | 3 | Acquisition of electrical signals from the body |
| 4 | ECG Electrode Clip Wires | As required | Connections between electrodes and the circuit |
| 5 | 9V Battery | 1 | Portable power source |
| 6 | DC-DC Voltage Converter | 1 | Voltage regulation from the battery supply |
| 7 | Resistors | Assorted | Amplifier feedback, biasing and signal-conditioning networks |
| 8 | Capacitors | Assorted | Filtering and power-supply decoupling |
| 9 | Perfboard | 1 | Physical circuit assembly |
| 10 | Jumper Wires | As required | Electrical interconnections |
| 11 | Battery Connector | 1 | Connection to the 9V battery |

## 3. Component Specifications and Functions

### 3.1 ESP32 Development Board

**Quantity:** 1

The ESP32 acts as the main controller of the system.

Functions:
- Reads the conditioned ECG signal through its analog input.
- Converts the analog input into digital samples using its ADC.
- Performs digital processing.
- Supports wireless communication through integrated Wi-Fi.
- Communicates with the receiving dashboard.

**ADC connection:** GPIO34.

GPIO34 is an input-only GPIO and is suitable for analog input applications.

### 3.2 LM324 Operational Amplifier

**Quantity:** 1

The LM324 is a quad operational amplifier IC containing four independent operational amplifier stages.

In this project, it is used in the analog signal-conditioning section.

Functions:
- Amplification of weak input signals.
- Analog signal conditioning.
- Supporting biasing and filtering networks, depending on the circuit configuration.

The exact configuration of the four internal amplifier stages has not been independently verified.

### 3.3 ECG Electrodes

**Quantity:** 3

The electrodes provide the interface for acquiring the electrical activity associated with the heart.

The three-electrode arrangement is identified as:

- RA – Right Arm
- LA – Left Arm
- RL – Right Leg

The exact electrode placement and their electrical connections to the LM324 circuit should be verified against the original circuit wiring.

### 3.4 Electrode Clip Wires

The clip wires connect the ECG electrodes to the analog signal-conditioning circuit.

They provide removable connections between the electrodes and the circuit.

### 3.5 9V Battery

**Quantity:** 1

A 9V battery is used as the portable power source.

The battery supplies power to the DC-DC voltage converter, which provides a regulated output for the circuit.

### 3.6 DC-DC Voltage Converter

**Quantity:** 1

A DC-DC converter is used to regulate the battery voltage.

The exact converter model and whether it is a buck or boost converter have not been confirmed.

The intended arrangement is to obtain a suitable regulated supply for the LM324 and ESP32.

The converter output voltage must be measured before connecting it to the circuit.

### 3.7 Resistors

The following resistor values were identified during project development:

| Resistor Value | Possible Application |
|---|---|
| 100 Ω | Current limiting or supporting circuit network |
| 1 kΩ | Signal-conditioning or feedback network |
| 10 kΩ | Biasing or feedback network |
| 33 kΩ | Reference-voltage network |
| 47 kΩ | Amplifier or biasing network |
| 100 kΩ | Feedback or biasing network |
| 1 MΩ | High-impedance input or feedback network |

**Note:** The exact placement and function of each resistor cannot be confirmed without the original circuit schematic or a clear photograph of the assembled board.

### 3.8 Capacitors

The following capacitor values were identified during development:

| Capacitor Value | Possible Application |
|---|---|
| 10 µF | Low-frequency filtering or supply smoothing |
| 100 µF | Power-supply smoothing |
| Small ceramic capacitors | Decoupling or filtering |

Some previously noted small capacitor markings were recorded as 0.1 pF and 0.01 pF. These values and units need physical verification before being included as confirmed component specifications.

### 3.9 Perfboard and Jumper Wires

The perfboard is used to assemble the analog signal-conditioning circuit.

Jumper wires provide connections between the ESP32, analog circuit and power-supply section.

## 4. Power Supply Arrangement

The system uses a 9V battery and a DC-DC converter.

The intended power arrangement is:

```text
       9V BATTERY
            |
            v
      DC-DC CONVERTER
            |
            v
      REGULATED SUPPLY
            |
       +----+----+
       |         |
       v         v
     LM324     ESP32
```

The actual converter output and the ESP32 board's power-input connection must be verified before operation.

The ESP32 ADC input must remain within its permitted voltage range.

## 5. Safety Considerations

- Use battery power only while electrodes are attached to a person.
- Do not connect a mains-powered supply, charger or USB-connected computer while electrodes are attached.
- Do not apply the 9V battery voltage directly to the ESP32 ADC pin.
- Check the converter output voltage before connecting the circuit.
- Ensure that the conditioned analog output remains within the ESP32 ADC input limits.
- This prototype is for educational purposes and is not a certified medical device.

## 6. Verification Status

| Item | Status |
|---|---|
| ESP32 development board | Confirmed |
| GPIO34 ADC input | Confirmed from project development |
| One LM324 IC | Confirmed |
| Three ECG electrodes | Identified |
| Electrode clip wires | Identified |
| 9V battery | Confirmed |
| DC-DC converter | Confirmed as used; type unverified |
| Individual resistor values | Previously identified; exact placement unverified |
| Capacitor values | Partially identified; some markings require verification |
| Exact LM324 circuit topology | Not verified |
| Exact power distribution | Not verified |

## 7. Conclusion

The hardware combines analog signal conditioning, digital signal acquisition and wireless communication using an ESP32 microcontroller.

The LM324 provides the analog front-end functionality, while the ESP32 performs ADC sampling and digital communication.

The 9V battery and DC-DC converter provide portable power for the prototype.

This component list documents the known hardware while clearly identifying specifications and connections that require further verification.