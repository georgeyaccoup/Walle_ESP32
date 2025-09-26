import whisper
import time
import requests
import os
import glob

# -----------------------------
# ESP32 Settings
# -----------------------------
ESP32_IP = "http://192.168.0.189/"  # <-- Replace with your ESP32 IP

# Dictionary of commands
COMMANDS = {
    "move forward": 1,
    "forward": 1,
    "move backward": -1,
    "backward": -1,
    "move right": 2,
    "right": 2,
    "move left": -2,
    "left": -2,
    "spin": 3,
    "stop": 4
}

def filter_command(transcribed_text):
    """Match transcription against predefined commands."""
    text = transcribed_text.lower().strip()
    for keyword, code in COMMANDS.items():
        if keyword in text:
            return code
    return None

def calculate_time(func, *args, **kwargs):
    """Measure execution time of a function."""
    start = time.time()
    result = func(*args, **kwargs)
    end = time.time()
    return result, end - start

def send_command_to_esp32(command_code):
    """Send command to ESP32 via HTTP."""
    try:
        url = f"{ESP32_IP}/command?cmd={command_code}"
        response = requests.get(url, timeout=2)
        if response.status_code == 200:
            print(f" Command {command_code} sent to ESP32")
        else:
            print(f" Failed to send command. Status: {response.status_code}")
    except Exception as e:
        print(" Error sending command to ESP32:", e)

def transcribe_audio(file_path, model):
    """Transcribe audio and send command if valid."""
    print(f"\n Processing {file_path}...")
    result, elapsed_time = calculate_time(model.transcribe, file_path)
    transcription = result["text"]

    print("Transcription:", transcription)
    print(f"⏱ Time consumed: {elapsed_time:.2f} sec")

    command_code = filter_command(transcription)
    if command_code is not None:
        print("Command detected:", command_code)
        send_command_to_esp32(command_code)
    else:
        print("No valid command detected.")

def process_all_files(folder_path):
    """Continuously process all .wav files in the folder."""
    model = whisper.load_model("small")

    # Get all wav files (record_1.wav, record_2.wav, etc.)
    wav_files = sorted(glob.glob(os.path.join(folder_path, "record_*.wav")))

    if not wav_files:
        print(" No audio files found.")
        return

    for file_path in wav_files:
        transcribe_audio(file_path, model)

# -----------------------------
# Example usage
# -----------------------------
folder_path = r"D:\San3a Tech\records"
process_all_files(folder_path)
