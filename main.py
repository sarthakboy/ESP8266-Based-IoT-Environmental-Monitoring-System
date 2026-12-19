
from fastapi import FastAPI
from excel_storage import save_reading, get_readings
app = FastAPI()

@app.get("/")
def home():
    return {"message": "IoT Temperature Monitoring API is running!"}

@app.post("/temperature")
def receive_temperature(data: dict):
    save_reading(data)
    return {
        "status": "success",
        "received_data": data
    }

@app.get("/temperature")
def read_temperature():

    readings = get_readings()

    return {
        "status": "success",
        "total_readings": len(readings),
        "data": readings
    }

