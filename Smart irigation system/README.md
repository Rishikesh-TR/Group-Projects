
# 🌱 Smart Irrigation System using Machine Learning & Live Weather Data

An IoT-based smart irrigation solution that uses **ESP32**, **real-time weather APIs**, and a **machine learning model** to optimize water usage by predicting irrigation duration intelligently.

---

## 📌 Project Overview

This project aims to reduce water waste and automate irrigation decisions by combining **soil and environmental sensors** with **weather forecasting** and **ML-based predictions**. The system runs on an **ESP32 microcontroller** and communicates with a **Flask-based ML API server** to receive irrigation duration in real-time.

---

## 🔧 Features

- 🌡️ Real-time sensing (Soil Moisture, Temperature, Humidity)
- ☁️ Live Weather Forecast using OpenWeatherMap API
- 🧠 ML Model for predicting irrigation duration (Regression)
- 🔄 ESP32–Flask communication over HTTP
- ⚙️ Relay-controlled water pump

---

## 🧠 Machine Learning Model

- **Algorithm**: Random Forest Regressor
- **Input Features**: Soil moisture, temperature, humidity, weather condition, rain prediction
- **Output**: Irrigation duration (seconds)
- **Frameworks**: scikit-learn, pandas, joblib

---

## 📁 Project Structure

```
smart-irrigation-ml/
├── esp32/
│   └──main
│      └── main.ino              # ESP32 Arduino code
├── ml_model/
│   ├── training_model.ipynb  # Jupyter Notebook for training
│   ├── irrigation_model.pkl  # Trained model (Random Forest)
│   └── app.py                # Flask API to serve predictions
├── data/
│   └── dataset.csv           # Sample training dataset
├── README.md                 # Project documentation
```

---

## 🚀 How It Works

1. ESP32 collects sensor data and sends it + weather API data to the Flask server.
2. Flask server receives data and passes it to the trained ML model.
3. The model predicts irrigation duration (in seconds).
4. ESP32 receives this duration and activates the pump for that time.
5. Optional: Data can be logged or visualized via a mobile or web app.

---

## 📡 Dependencies

### ESP32 Code:
- ArduinoJson
- WiFi.h
- HTTPClient.h
- DHT.h

### Python / Flask API:
- Flask
- scikit-learn
- pandas
- joblib
- requests

Install dependencies:

```bash
pip install flask scikit-learn pandas joblib requests
```

---

## 🔌 Setup Instructions

### 1. Train & Export Model
Run `training_model.ipynb`, generate `model.pkl`, and move it to `flask_server/`.

### 2. Run Flask Server
```bash
cd flask_server
python app.py
```

### 3. Upload ESP32 Code
- Open `main.ino` in Arduino IDE.
- Install required libraries.
- Flash the code to your ESP32.
- Make sure the IP and API URLs match in the code.

---


## 🔭 Future Scope

- Mobile app for remote monitoring
- Edge ML on ESP32 (TinyML)
- Crop-specific ML models
- Solar power integration
- Cloud-based data storage

---

## 📚 References

- [ESP32 Documentation](https://www.espressif.com/en/products/socs/esp32/resources)
- [OpenWeatherMap API](https://openweathermap.org/api)
- [Scikit-learn Docs](https://scikit-learn.org/stable/)
- DHT11 Sensor Datasheet
- Hands-On ML by Aurélien Géron

---


## ✍️ Author

**Rishikesh TR**
B.Tech ELC @ Amrita Vishwa Vidyapeetham  
Location: Thrissur, India

**Suraj Prasanth**
B.Tech ELC @ Amrita Vishwa Vidyapeetham  
Location: Palakkad, India

**R Kashinathan**
B.Tech ELC @ Amrita Vishwa Vidyapeetham  
Location: Kollam, India

**Vaishnav B Ajith**
B.Tech ELC @ Amrita Vishwa Vidyapeetham  
Location: Thrissur, India

---

> 💧 Grow smarter. Save water. Farm better.
