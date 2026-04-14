# Smart Home Circuit Diagrams

This document contains the wiring instructions for both Phase 1 (Relay) and Phase 2 (MOSFET PWM).

---

## ⚡ CRITICAL POWER WARNING
> [!CAUTION]
> **USB Power Limitation**: Standard USB ports provide 5V and a maximum of 500mA - 900mA. 
> - **Motors (Fans)**: Even small 5V fans can draw significant current at startup, potentially causing the Arduino to reset or damaging your computer's USB port.
> - **12V Devices**: If you use 12V fans or LED strips, they **will not work** properly from a 5V USB source.
> - **Recommendation**: Always use an **External Power Supply** (e.g., 12V 2A DC Adapter) for the Fan and Light. Ensure the Ground (GND) of that supply is connected to the Arduino GND.

---

## Phase 1: Relay-Based Control (ON/OFF)

### Component List
- Arduino Uno
- PIR Motion Sensor (HC-SR501)
- 2-Channel Relay Module (5V)
- DC Fan & LED Light
- External 12V DC Power Supply

### Pin Mapping
| Component | Arduino Pin | Notes |
| :--- | :--- | :--- |
| PIR VCC | 5V | |
| PIR GND | GND | |
| PIR OUT | Pin 2 | Input |
| Relay VCC | 5V | Powers the relay coils |
| Relay GND | GND | |
| Relay IN1 | Pin 8 | Controls Fan |
| Relay IN2 | Pin 9 | Controls Light |

### Wiring Diagram
```mermaid
graph LR
    P[PIR Sensor] -->|Pin 2| A[Arduino Uno]
    A -->|Pin 8| R1[Relay 1 Fan]
    A -->|Pin 9| R2[Relay 2 Light]
    PS[12V Power +] --- R1
    PS --- R2
    R1 --- F[DC Fan]
    R2 --- L[LED Light]
    F --- PS_GND[12V Power -]
    L --- PS_GND
    PS_GND --- UnoGND[Arduino GND]
```

---

## Phase 2: MOSFET-Based Control (PWM Dimming)

### Component List
- Arduino Uno
- PIR Motion Sensor
- 2x IRLZ44N MOSFETs (Logic-Level)
- 2x 220Ω Resistors (Gate Resistors)
- 2x 10kΩ Resistors (Pull-down Resistors)
- 1x 1N4007 Diode (Flyback Diode for Fan)
- DC Fan & LED Strip

### Pin Mapping
| Component | Arduino Pin | Notes |
| :--- | :--- | :--- |
| PIR OUT | Pin 2 | Input |
| Fan Gate | Pin 3 | PWM Output |
| Light Gate | Pin 5 | PWM Output |

### Detailed Wiring (Per Output)
1. **Arduino Pin** -> **220Ω Resistor** -> **MOSFET Gate** (Pin 1).
2. **10kΩ Resistor** between **MOSFET Gate** and **GND** (Crucial for safety).
3. **MOSFET Source** (Pin 3) -> **Common GND**.
4. **MOSFET Drain** (Pin 2) -> **Negative (-) terminal** of Fan/LED.
5. **Positive (+) terminal** of Fan/LED -> **12V DC+**.
6. **1N4007 Diode**: Place in parallel with the Fan (Silver band/Cathode to 12V+, Anode to MOSFET Drain).

### Wiring Diagram
```mermaid
graph TD
    P[PIR Sensor] -->|Pin 2| Uno[Arduino Uno]
    Uno -->|Pin 3| R1[220 ohm] --> G1[Gate - Q1 Fan]
    Uno -->|Pin 5| R2[220 ohm] --> G2[Gate - Q2 LED]
    
    subgraph Power
    12V[12V DC +]
    GND[Common GND]
    end
    
    12V --- F[DC Fan]
    12V --- L[LED Strip]
    
    F --- D1[Drain - Q1]
    L --- D2[Drain - Q2]
    
    S1[Source - Q1] --- GND
    S2[Source - Q2] --- GND
    
    G1 --- P1[10k Pulldown] --- GND
    G2 --- P2[10k Pulldown] --- GND
    
    F -.-|Parallel| Di[1N4007 Flyback Diode]
```
