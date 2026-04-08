# CSLAB - Project Smart Coffee Capsules Dispenser

> A smart IoT system developed for the **CSLAB course** at **ISEP**, integrating embedded systems, web communication, and real-time monitoring.  
> The project implements a **Smart Coffee Capsules Dispenser** using **ESP32**, **NFC login**, **MQTT communication**, **modeling systems (UML)** and a **web application** for capsule management.

---

## 👨‍💻 Author

- **Henrique Teixeira - 1200883**
- **João Dias - 1200885**

**Instituto Superior de Engenharia do Porto (ISEP), Portugal**  
*Master’s Degree in Critical Computing Systems Engineering*

📧 Email: [henriqueteixeira227@gmail.com]  
🔗 LinkedIn: [https://www.linkedin.com/in/henrique-teixeira-032562261](https://www.linkedin.com/in/henrique-teixeira-032562261)

---

## 🧭 Overview

This project aims to design and implement a **smart coffee capsule dispenser** to be used in the **CISTER research center**.  
The dispenser allows authenticated users to select coffee flavors (A, B or C), monitors capsule availability, and automatically updates a centralized system in real time.

The repository contains:
- The **complete project source code** (`Projeto Smart Coffee Machine`)  
- The **official project description** (`Smart Coffee Machine.pdf`)  
- The **final report and documentation** (`REPORT_CSLAB_1200883_1200885.pdf`), unfortunately written in Portuguese (PT-PT) which is my native language.

---

## ⚙️ Project Summary

The **Smart Coffee Capsules Dispenser** provides intelligent control of coffee capsule inventory.  
It integrates sensors, actuators, and IoT communication to ensure that capsules are always available and system information is updated across multiple dispensers in the building.

### Key Features
- **User authentication via NFC card**
- **Capsule detection and inventory monitoring**
- **Automatic refill alerts**
- **Real-time data sharing through MQTT**
- **Web interface for monitoring and management**
- **Servo-controlled dispensing mechanism**
- **Failure detection and hazard mitigation**

---

## 🧩 Technologies Used

| Component | Technologies |
|------------|---------------|
| **Microcontroller** | ESP32 |
| **Programming Languages** | C++, Assembly (Xtensa ISA), JavaScript |
| **Communication Protocols** | MQTT, Wi-Fi |
| **Web Technologies** | Node.js, Express.js, HTML, CSS, JavaScript |
| **Sensors & Actuators** | TCRT5000 (infrared), Servo Motor S90, RC522 (NFC), LCD 16x2, Buttons |
| **Development Tools** | Arduino IDE, Visual Studio Code, Eclipse Papyrus (UML), Git |
| **Architecture** | Client–Server IoT system with distributed communication |
| **Database/Storage** | Text files managed by the Node.js web app |

---

## 🧱 UML System Modeling with Papyrus

- To design the system architecture, the Papyrus modeling tool was used to represent the different subsystems and their interactions within the Smart Coffee Machine.
- **Eclipse Papyrus**, an open-source tool for Model-Based Systems Engineering (MBSE), was chosen for its compatibility with the SysML language, allowing structured system modeling through block definition diagrams (BDDs), internal block diagrams (IBDs), and use case diagrams.
- The modeling process followed the step-by-step guidance provided in the **"Papyrus Tutorial – A Practical Guide to Systems Modeling with Papyrus and SysML" by C. R. Pierce (Version 1.0.0)**, available on Amazon and **included in the project** under the `CSLAB/Projeto Smart Coffee Machine/CoffeMachine` folder.
- The project achieved a clear representation of the Smart Coffee Machine’s architecture by using Eclipse Papyrus, improving system understanding, modular design, and documentation quality.

---

## 🧠 System Architecture

The dispenser system is divided into two main components:

### 1. **Embedded System (ESP32)**
- Handles sensor input (NFC, Infrared, buttons)
- Controls actuators (servo motor, LEDs, LCD)
- Publishes and subscribes to MQTT topics for data exchange
- Executes low-level LED control using **Assembly**

### 2. **Web Application**
- Built with **Node.js** and **Express.js**
- Communicates with the ESP32 via **MQTT**
- Stores and processes capsule inventory data
- Provides a **real-time HTML dashboard** for monitoring usage and stock per floor
- Displays logs of all capsule transactions

---

## 🚀 How to Run the Project

### 🧩 ESP32 Firmware
1. Open the `.ino` file in **Arduino IDE**.
2. Install required libraries (`WiFi`, `PubSubClient`, `ESP32Servo`, `MFRC522`, `LiquidCrystal_I2C`, `ArduinoJson`).
3. Configure Wi-Fi and MQTT broker credentials.
4. Upload the firmware to the ESP32.

### 🌐 Web Application
1. Extract `Projeto Smart Coffee Machine` folder.
2. Navigate to the web app directory (contains `web_app.js` file).
3. Install dependencies:
   ```bash
   npm install
   ```
4. Run the server:
   ```bash
   node web_app.js
   ```
5. Open the web interface in your browser (default: `http://localhost:3000`).

---

## 📊 Results and Validation

The system:
- Authenticates users via NFC.
- Detects coffee capsule stock in real time.
- Publishes updates to the MQTT broker and Web App.
- Displays capsule data and history on a live HTML dashboard.

All results, system diagrams, and validation tests are detailed in **`REPORT_CSLAB_1200883_1200885.pdf`**.

---

## 📘 Documentation

For complete project specifications:
- **📄 `Smart Coffee Machine.pdf`** — Official project description, objectives, and requirements.  
- **📕 `REPORT_CSLAB_1200883_1200885.pdf`** — Full final report with diagrams, implementation details, and results.

---

## 🏁 Summary

The **Smart Coffee Capsules Dispenser** represents a full IoT solution integrating **embedded systems**, **web technologies**, and **real-time communication**.  
It combines hardware control, software logic, and networked data sharing — providing an intelligent, connected coffee management system.

---
