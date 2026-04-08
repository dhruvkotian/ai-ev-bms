# AI-Driven EV Battery Management System (BMS)

## Overview

This project implements an **AI-powered Battery Management System (BMS)** using **ESP32** for real-time monitoring and prediction of battery health parameters.

The system integrates **sensor data + edge AI (TensorFlow Lite)** to predict battery conditions and enable smarter energy management.

---

## Key Features

* 🔋 Real-time battery parameter monitoring
* 🤖 AI-based prediction using TensorFlow Lite
* 📡 Edge deployment on ESP32 (no cloud dependency)
* ⚙️ Lightweight embedded inference
* 📊 Dataset-driven model training

---

## System Architecture

1. Sensors collect battery data (voltage, temperature, current)
2. ESP32 processes raw data
3. TensorFlow Lite model performs inference
4. Output: Battery condition / anomaly detection

---

## 🛠️ Technologies Used

* ESP32 (Embedded System)
* TensorFlow Lite for Microcontrollers
* Arduino IDE / Embedded C++
* Machine Learning (Regression/Classification)
* IoT Concepts

---

## 📂 Project Structure

```
ai-ev-bms/
│── firmware/         # ESP32 code
│── model/            # AI model files
│── data/             # Training datasets
│── images/           # Project visuals
│── README.md
```

---

## 📸 Project Images

### System Architecture
![Architecture](images/architecture.jpg)

### Hardware Setup

![Setup](images/setup.jpg)

### Web Dashboard 

![Dashboard](images/dashboard.jpg)

---

## ⚙️ How It Works

* Sensor data → Preprocessed → Fed into ML model
* Model predicts battery condition in real-time
* System can be extended for:

  * Fault detection
  * Battery life estimation
  * Smart charging systems

---

## 📈 Future Improvements

* Add SOC (State of Charge) estimation
* Cloud dashboard integration
* Predictive maintenance alerts
* Integration with EV systems

---

## 👨‍💻 Author

Dhruv Kotian

---

## ⭐ Note

This project demonstrates the integration of **AI with embedded systems**, showcasing real-world application in EV battery management.


## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
