# 🛠️ Step-by-Step Hardware Assembly Guide

The best way to build this is the **"Hybrid Path"**: 
1. Build the full MOSFET circuit now.
2. Use **5V USB power and LEDs** to test today.
3. Swap to **12V and Motors** tomorrow with only two wire changes.

---

## 🏗️ The Hybrid Setup (Current Goal)

### Step 1: Logic & Input
1. **PIR Sensor**: VCC to 5V, GND to GND, OUT to **Pin 2**.
2. **Arduino Ground**: Connect Arduino **GND** to your breadboard's Negative (-) rail.

### Step 2: The MOSFET Switch (Build this once)
1. Push the two **IRLZ44N** MOSFETs into the breadboard.
2. Connect a **220Ω resistor** from Arduino **Pin 3** to MOSFET 1 **Gate** (Left pin).
3. Connect a **220Ω resistor** from Arduino **Pin 5** to MOSFET 2 **Gate** (Left pin).
4. Connect a **10kΩ resistor** from each **Gate** to **GND** (The Negative rail).
5. Connect both MOSFET **Sources** (Right pin) to **GND** (The Negative rail).

### Step 3: Temporary 5V LED Load
1. Connect a jumper wire from the Arduino **5V pin** to the breadboard's **Positive (+) rail**.
2. Push your **LEDs and 220Ω resistors** into the breadboard.
3. Connect the **Resistor -> LED Anode** (+) to the breadboard's **Positive (+) rail**.
4. Connect the **LED Cathode** (-) to the MOSFET **Drain** (Middle pin).
    - MOSFET 1 Drain -> LED 1 (Fan)
    - MOSFET 2 Drain -> LED 2 (Light)

---

## ⚡ Tomorrow: Migrating to 12V Power

When you are ready to switch to your 12V battery and real motors, follow these **3 simple changes**:

1. **Change Power Source**: 
   - **Remove** the jumper wire connecting Arduino 5V to the breadboard Positive rail.
   - **Connect** your 12V Battery Positive (+) to the breadboard Positive rail.
   - *Ensure the 12V Negative (-) stays connected to the shared Ground!*
2. **Swap the Loads**:
   - **Remove** the LEDs and their resistors.
   - **Connect** the Fan/LED strip Positive (+) to the 12V Positive rail.
   - **Connect** the Fan/LED strip Negative (-) to the MOSFET Drains.
3. **Add Protection**:
   - Plug in the **1N4007 Diode** across the Fan terminals (Silver band to 12V+).

---
The PIR detects human presence.
1.  **VCC**: Connect to Arduino **5V** pin.
2.  **GND**: Connect to Arduino **GND** pin.
3.  **OUT**: Connect to Arduino **Digital Pin 2**.
    *   *Tip*: On most PIR sensors (HC-SR501), the orange dial for "Time" should be turned fully counter-clockwise (minimum delay) because our code handles the timing.

---

### Step 2: The Fan MOSFET (Output 1)
We use the **IRLZ44N** to handle the motor power.
1.  **Placement**: Push the MOSFET into the breadboard.
2.  **Gate Resistor**: Connect a **220Ω resistor** from Arduino **Pin 3** to the MOSFET **Gate (Pin 1)**.
3.  **Pull-down**: Connect a **10kΩ resistor** from the MOSFET **Gate (Pin 1)** to **GND**.
4.  **Source**: Connect the MOSFET **Source (Pin 3)** directly to the common **GND** rail.

---

### Step 3: The Light MOSFET (Output 2)
1.  **Gate Resistor**: Connect a **220Ω resistor** from Arduino **Pin 5** to the second MOSFET **Gate (Pin 1)**.
2.  **Pull-down**: Connect a **10kΩ resistor** from the MOSFET **Gate (Pin 1)** to **GND**.
3.  **Source**: Connect the MOSFET **Source (Pin 3)** to the common **GND** rail.

---

### Step 4: Connecting the Loads (Fan & Light)
1.  **Positive Side**: Connect the **Positive (+)** wire of your Fan and the **Positive (+)** wire of your LED strip to the **12V Positive (+)** rail of your power supply.
2.  **Negative Side**: 
    - Connect the **Fan Negative (-)** wire to the **Drain (Pin 2)** of the first MOSFET.
    - Connect the **LED Negative (-)** wire to the **Drain (Pin 2)** of the second MOSFET.

---

### Step 5: Inductive Protection (Flyback Diode)
*Crucial for the motor!*
1.  Take your **1N4007 Diode**.
2.  Identify the **Silver Band** (Cathode).
3.  Connect the **Silver Band** to the **12V Positive (+)**.
4.  Connect the other end to the **Fan MOSFET Drain (Pin 2)**.
    *   *Note*: Since you have a plastic fan blade mounted, the motor has more "momentum." When you turn it off, the motor will continue to spin for a moment, generating electricity (Back EMF). The diode is absolutely mandatory here to prevent this energy from damaging the MOSFET.

---

### Step 6: Power & Common Ground
> [!IMPORTANT]
> This is the most critical step.
1.  Connect the **Negative (-)** terminal of your 12V power supply to the breadboard **GND rail**.
2.  Connect the breadboard **GND rail** to the Arduino **GND pin**.
3.  Double-check all wires.
4.  Plug in the **USB cable** first (to power logic), then plug in the **12V adapter**.

---

### ✅ Pre-Flight Checklist
- [ ] Is there a resistor between Arduino pins and MOSFET gates?
- [ ] Are the 10k resistors connected to GND?
- [ ] Is the diode silver band facing the positive 12V rail?
- [ ] Is the Arduino ground connected to the 12V supply ground?

**Once this is wired, upload the code from `phase2_pwm.ino` and open the Dashboard!**

---

### 🌪️ Mechanical Considerations (For Fan-Mounted Motors)

Since you have added the mass of a plastic fan blade to the motor, keep these physical tips in mind:

1.  **Motor Mounting**: Secure the motor body to a stable base (e.g., using a bracket or zip-ties). Without the blade, the motor stays still; with the blade, vibration or "torque twist" can cause the motor to move and pull its wires out of the breadboard.
2.  **Start-up Current**: A motor with a fan blade takes more energy to *start* moving than an empty motor. If you notice your Arduino resetting exactly when the fan starts, it means the "inrush current" is pulling too much from your power supply. Consider adding a **large electrolytic capacitor** (e.g., 100uF - 1000uF) across the 12V and GND rails on your breadboard to act as a buffer.
3.  **Airflow**: If you are testing at 100% speed for long periods, check if the MOSFET gets hot to the touch. The IRLZ44N is very efficient, but a heavy load can cause it to warm up. 
4.  **Finger Safety**: Always stay clear of the blades when powering up. Even a small plastic fan can sting or break if it hits something at high RPM.
