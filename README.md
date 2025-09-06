# ESP32-S3 Cardputer — Islamic Prayer Times Display

A smart embedded application for the M5Stack Cardputer (ESP32-S3) that connects to WiFi, determines your location via IP, fetches daily Islamic prayer times from an online API, and displays them on the device.  
Manual refresh and robust error handling are included.

---

## 🚀 Features

- Connects to WiFi and synchronizes time via NTP
- Determines location (city, country, latitude, longitude) using IP geolocation
- Fetches daily prayer times from the AlAdhan API
- Displays all prayer times for today in a clear layout
- Manual refresh via keyboard ('r' key)
- Error messages shown on display for WiFi/API issues

---

## 🛠️ Hardware Requirements

- [M5Stack Cardputer (ESP32-S3)](https://shop.m5stack.com/products/m5stack-cardputer-esp32-s3)
- USB-C cable for programming
- WiFi network

---

## 📦 Setup Instructions

1. **Clone this repository:**
   ```bash
   git clone https://github.com/yourusername/cardputer-prayer-times-display.git
   cd cardputer-prayer-times-display
   ```

2. **Install [PlatformIO](https://platformio.org/) (if not already):**
   - VSCode: Install PlatformIO IDE extension
   - CLI: `pip install platformio`

3. **Configure WiFi credentials:**
   - Edit `src/main.cpp` and set your WiFi SSID and password:
     ```cpp
     const char *ssid = "YOUR_WIFI_SSID";
     const char *password = "YOUR_WIFI_PASSWORD";
     ```

4. **Build and upload the firmware:**
   ```bash
   pio run --target upload
   ```

5. **Open the serial monitor (optional):**
   ```bash
   pio device monitor
   ```

---

## 📋 Usage Guide

- On boot, the device connects to WiFi, syncs time, and fetches your location.
- Press the **'r'** key on the Cardputer keyboard to refresh prayer times for today.
- The display shows:
  - Location (city, latitude, longitude)
  - All five daily prayer times (Fajr, Dhuhr, Asr, Maghrib, Isha)
- Errors (WiFi/API) are shown on the display.

---

## ⚠️ Troubleshooting

- **WiFi not connecting:**  
  - Double-check SSID and password in `main.cpp`
  - Ensure your network is 2.4GHz (ESP32 does not support 5GHz)
- **API/location errors:**  
  - Check internet connectivity
  - API rate limits may apply; try again later
- **Display issues:**  
  - Confirm Cardputer is properly initialized and powered

---

## 🧩 Contributing

Pull requests and suggestions are welcome!  
Please open issues for bugs or feature requests.

---

## 📄 License

This project is licensed under the MIT License.

---

## 🙏 Credits

- [M5Stack Cardputer](https://m5stack.com/)
- [AlAdhan Prayer Times API](https://aladhan.com/prayer-times-api)
- [ip-api.com](http://ip-api.com/) for geolocation
