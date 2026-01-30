# SmartGuard: Auto-Ventilating Vehicle Safety System

**SmartGuard** is an Arduino-based environmental safety system designed to monitor vehicle cabin conditions. It continuously tracks air quality and automatically intervenes to ensure passenger safety during critical events.

## 📖 Description
This project utilizes analog gas sensors to detect hazardous levels of **Carbon Monoxide (CO)** and **Smoke**. Upon detecting dangerous air quality levels, the system triggers immediate audiovisual alerts and actuates a servo motor mechanism to **automatically open the windows**, facilitating instant ventilation.

## ✨ Features
* **Real-Time Monitoring:** Continuously reads data from analog gas sensors.
* **Automatic Ventilation:** Uses a servo motor to physically open a window (or vent) when thresholds are exceeded.
* **Visual Alerts:** Specific LEDs light up to indicate which hazard (CO or Smoke) is detected.
* **Audible Alarm:** A buzzer sounds to alert the driver and passengers immediately.
* **Serial Logging:** Outputs sensor data to the Serial Monitor for debugging and calibration.

## 🛠️ Hardware Requirements
* **Arduino Board** (Uno)
* **MQ-7 Sensor** (Carbon Monoxide)
* **MQ-2** (Smoke/Gas)
* **Servo Motor** (Micro Servo SG90 or MG996R for window actuation)
* **Piezo Buzzer**
* **LEDs** (x2, e.g., Red for CO, Yellow for Smoke)
* **Resistors** (220Ω for LEDs)
* **Jumper Wires & Breadboard**

## 🚀 How It Works
1.  **Monitoring:** The system reads analog values from pins `A0` and `A1`.
2.  **Comparison:** These values are compared against pre-set safety thresholds (`coThreshold` and `smokeThreshold`).
3.  **Trigger:**
    * **If Safe:** The Servo remains in the "Closed" position (0° or 90°), and the system remains silent.
    * **If Hazard Detected:**
        * The **Buzzer** activates.
        * The corresponding **LED** lights up.
        * The **Servo Motor** rotates to the "Open" position (180°), simulating the window rolling down to clear the toxic gas.

