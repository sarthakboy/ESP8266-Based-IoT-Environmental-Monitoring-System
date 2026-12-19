# 🌍 ESP8266-Based IoT Environmental Monitoring System

<p align="center">
  <b>Bringing Embedded Systems and IoT Backend Communication Together!</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP8266-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/Language-C%2B%2B-orange?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/Backend-FastAPI-009688?style=for-the-badge&logo=fastapi" />
  <img src="https://img.shields.io/badge/Protocol-HTTP%20%7C%20REST-blueviolet?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Data%20Format-JSON-lightgrey?style=for-the-badge&logo=json" />
</p>

## 🚀 Overview

This project demonstrates an IoT-based environmental monitoring system that collects real-time temperature and humidity readings using a **DHT11 sensor connected to an ESP8266**.

The ESP8266 reads sensor data and transmits it wirelessly over Wi-Fi to a **Python FastAPI backend** using HTTP POST requests with JSON payloads.

The backend receives the sensor readings and stores them in an Excel file, making the collected environmental data available for further analysis.

The project demonstrates how embedded hardware can communicate with a Python-based backend through REST APIs.

## ✨ Key Features

- 🌡️ **Temperature Monitoring:** Reads ambient temperature using DHT11.
- 💧 **Humidity Monitoring:** Measures environmental humidity.
- 📡 **Wireless Communication:** Transmits sensor readings through ESP8266 Wi-Fi.
- 🔗 **REST API Integration:** Sends sensor data to FastAPI using HTTP POST.
- 📦 **JSON Data Exchange:** Structures sensor readings into JSON format.
- 🐍 **Python Backend:** Processes incoming sensor data using FastAPI.
- 📊 **Excel Data Storage:** Stores received readings for future analysis.
- 🔄 **Automatic Data Transmission:** Sends sensor readings every 10 seconds.

## 🏗️ System Architecture

The system follows a simple IoT communication architecture:

```text
       ENVIRONMENT
            |
            ▼
       ┌─────────┐
       │  DHT11  │
       │ Sensor  │
       └────┬────┘
            |
            ▼
       ┌─────────┐
       │ ESP8266 │
       │  NodeMCU│
       └────┬────┘
            |
            | Wi-Fi
            ▼
       ┌──────────────┐
       │   HTTP POST  │
       │ JSON Payload │
       └──────┬───────┘
              |
              ▼
       ┌──────────────┐
       │   FastAPI    │
       │ Python Server│
       └──────┬───────┘
              |
              ▼
       ┌──────────────┐
       │ Excel Storage│
       │  Readings    │
       └──────────────┘
```

## 🔧 Hardware Requirements

| Component | Purpose |
|---|---|
| ESP8266 NodeMCU | Microcontroller and Wi-Fi connectivity |
| DHT11 Sensor | Temperature and humidity measurement |
| Jumper Wires | Hardware connections |
| USB Cable | Programming and power supply |
| Wi-Fi Network | Wireless data transmission |

## 💻 Software & Technologies

| Technology | Application |
|---|---|
| Embedded C/C++ | ESP8266 firmware development |
| Arduino IDE | Firmware development and uploading |
| ESP8266WiFi | Wi-Fi connectivity |
| ESP8266HTTPClient | HTTP communication |
| ArduinoJson | JSON payload generation |
| Python | Backend development |
| FastAPI | REST API development |
| Excel | Sensor data storage |
| VS Code | Backend development |

## 🔌 Hardware Connections

| DHT11 Pin | ESP8266 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | D5 (GPIO14) |

**Note:** Check your DHT11 module's operating voltage and pinout before connecting it.

## 🔄 How It Works

**1. Sensor Data Acquisition**

The DHT11 sensor measures environmental temperature and humidity. The ESP8266 reads both values through its digital interface.

**2. Wi-Fi Connection**

The ESP8266 connects to the configured Wi-Fi network using its SSID and password.

**3. JSON Payload Generation**

The sensor readings are structured into a JSON object:

```json
{
  "device_id": "esp8266_01",
  "temperature": 28,
  "humidity": 65
}
```

**4. HTTP POST Request**

The ESP8266 sends the JSON payload to the FastAPI backend.

Endpoint:

```http
POST /temperature
Content-Type: application/json
```

**5. Backend Processing**

FastAPI receives the incoming JSON data and passes it to the Excel storage module.

**6. Data Storage and Retrieval**

The readings are stored in Excel and can be retrieved through a GET API endpoint.

## 🌐 API Endpoints

| Method | Endpoint | Description |
|---|---|---|
| GET | `/` | Checks whether the API server is running |
| POST | `/temperature` | Receives temperature and humidity readings |
| GET | `/temperature` | Retrieves stored sensor readings |

### Example API Response

**POST /temperature**

```json
{
  "status": "success",
  "received_data": {
    "device_id": "esp8266_01",
    "temperature": 28,
    "humidity": 65
  }
}
```

**GET /temperature**

Returns the total number of stored readings and the collected sensor data.

## ⚙️ Project Setup

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/ESP8266-Based-IoT-Environmental-Monitoring-System.git

cd ESP8266-Based-IoT-Environmental-Monitoring-System
```

### 2. Configure ESP8266 Firmware

Open the firmware in Arduino IDE.

Update your Wi-Fi credentials:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

Configure the backend URL using your computer's local IPv4 address:

```cpp
const char* serverUrl =
"http://YOUR_PC_IP:8000/temperature";
```

Install the required Arduino libraries:
- DHT11
- ArduinoJson

Make sure the ESP8266 board package is installed in Arduino IDE.

### 3. Configure the Python Backend

Navigate to the backend directory:

```bash
cd backend
```

Install the dependencies:

```bash
pip install fastapi uvicorn openpyxl
```

Run the FastAPI server:

```bash
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

**Important:** Ensure that your ESP8266 and computer are connected to the same local network. Allow incoming connections to port 8000 through your firewall if required.

### 4. Verify API Communication

Open your browser:

```text
http://localhost:8000/
```

To view collected readings:

```text
http://localhost:8000/temperature
```

## 📁 Suggested Project Structure

```text
ESP8266-Based-IoT-Environmental-Monitoring-System/
│
├── firmware/
│   └── esp8266_firmware.ino
│
├── backend/
│   ├── main.py
│   └── excel_storage.py
│
├── data/
│   └── temperature_data.xlsx
│
├── requirements.txt
│
└── README.md
```

## 🎯 Learning Outcomes

Through this project, I explored:

- Interfacing a DHT11 digital sensor with ESP8266.
- Establishing Wi-Fi connectivity in an embedded device.
- Implementing HTTP POST requests from a microcontroller.
- Understanding REST API communication.
- Creating and transmitting JSON payloads.
- Developing a Python backend using FastAPI.
- Receiving and storing IoT sensor data using Excel.
- Understanding end-to-end communication between embedded hardware and backend systems.

## 🔮 Future Improvements

- [ ] Add real-time temperature and humidity visualization.
- [ ] Integrate MQTT for lightweight IoT communication.
- [ ] Add a web-based monitoring dashboard.
- [ ] Implement historical data analysis.
- [ ] Add multiple ESP8266 devices.
- [ ] Implement HTTPS communication and API authentication.

## 🎥 Project Demonstration

**Watch the project working!**

🔗 LinkedIn Demo: **[Add Your LinkedIn Post Link Here]**

## 👨‍💻 Developer

**Sarthak Pandey**

Embedded Systems | Firmware Development | IoT

- GitHub: [Your GitHub Profile](https://github.com/YOUR_USERNAME)
- LinkedIn: [Your LinkedIn Profile](https://www.linkedin.com/)

---

<p align="center">
  <b>Built with curiosity, embedded systems, and a passion for IoT! 🚀</b>
</p>
