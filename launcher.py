# launcher.py
import subprocess

# Paths to your scripts
DOWNLOAD_SCRIPT = r"D:\San3a Tech\wale\code\download_every_2sec.py"
TRANSCRIBE_SCRIPT = r"D:\San3a Tech\wale\code\Test.py"

processes = []

try:
    # Start the download script
    p1 = subprocess.Popen(["python", DOWNLOAD_SCRIPT])
    processes.append(p1)

    # Start the transcription script
    p2 = subprocess.Popen(["python", TRANSCRIBE_SCRIPT])
    processes.append(p2)

    print(" System started! Both scripts are running.")

    # Keep launcher alive
    for p in processes:
        p.wait()

except KeyboardInterrupt:
    print("🛑 Stopping all processes...")
    for p in processes:
        p.terminate()
