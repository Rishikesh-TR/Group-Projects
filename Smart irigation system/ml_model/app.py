from flask import Flask, request, jsonify
import joblib
import numpy as np

app = Flask(__name__)

# Load the trained model
model = joblib.load("irrigation_model.pkl")

@app.route('/predict', methods=['POST'])
def predict():
    data = request.get_json(force=True)

    # Extract features from JSON input
    try:
        soil = float(data['soil'])
        temp = float(data['temp'])
        humidity = float(data['humidity'])
        weather_temp = float(data['weather_temp'])
        weather_humidity = float(data['weather_humidity'])
        rain = int(data['rain'])
    except (KeyError, ValueError) as e:
        return jsonify({"error": "Invalid input format or missing fields"}), 400

    # Prepare features as array for prediction
    features = np.array([[soil, temp, humidity, weather_temp, weather_humidity, rain]])

    # Predict irrigation duration
    predicted_duration = model.predict(features)[0]
    predicted_duration = max(0, int(round(predicted_duration)))  # Ensure non-negative integer

    return jsonify({"duration": predicted_duration})

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
