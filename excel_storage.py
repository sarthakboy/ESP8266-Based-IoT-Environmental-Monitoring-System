
from openpyxl import Workbook, load_workbook
import os

FILE_NAME = "sensor_data.xlsx"

def save_reading(data):

    if os.path.exists(FILE_NAME):
        workbook = load_workbook(FILE_NAME)
        sheet = workbook.active
    else:
        workbook = Workbook()
        sheet = workbook.active

        sheet.append([
            "Device ID",
            "Temperature",
            "Humidity"
        ])

    sheet.append([
        data["device_id"],
        data["temperature"],
        data["humidity"]
    ])

    workbook.save(FILE_NAME)
    
def get_readings():
    if os.path.exists(FILE_NAME):
        workbook = load_workbook(FILE_NAME)
        sheet = workbook.active
        readings = []
        for row in sheet.iter_rows(min_row=2, values_only=True):
            readings.append({
                "device_id": row[0],
                "temperature": row[1],
                "humidity": row[2]
            })
        return readings
    else:
        return []
