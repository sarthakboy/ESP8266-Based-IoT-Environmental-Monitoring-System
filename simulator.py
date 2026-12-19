
import requests
import time
import random

API_URL = "http://127.0.0.1:8000/temperature"

while True:
    temperature = round(random.uniform(20, 40), 2)
    humidity = round(random.uniform(40, 80), 2)

    data = {
        "device_id": "ESP32_01",
        "temperature": temperature,
        "humidity": humidity
    }

    response = requests.post(API_URL, json=data)

    print("Sent:", data)
    print("Server response:", response.json())

    time.sleep(5)
