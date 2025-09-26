import requests
import time
import os

ESP32_IP = "192.168.0.189"  # <-- replace with your ESP32 IP
SAVE_DIR = r"D:\San3a Tech\records"

# Make sure the directory exists
os.makedirs(SAVE_DIR, exist_ok=True)

counter = 0  # keep track of file numbers

while True:
    try:
        url = f"http://{ESP32_IP}/record"
        r = requests.get(url)

        # Save with incremental filename (record_1.wav, record_2.wav, ...)
        counter += 1
        save_path = os.path.join(SAVE_DIR, f"record_{counter}.wav")

        with open(save_path, "wb") as f:
            f.write(r.content)
        print(f"Saved {save_path}")

    except Exception as e:
        print("Error:", e)

    time.sleep(2)  # wait 2 seconds before downloading again
