

# Walle_ESP32: Semi-Humanoid Robot Powered by ESP32

Welcome to the Walle_ESP32 repository! This project showcases a semi-humanoid robot named Walle, designed to interact with humans and perform tasks using reinforcement learning and intelligent AI commands. The robot is powered by an ESP32 microcontroller and leverages Python, OpenAI voice-to-text, and ChatGPT API for advanced decision-making.

##  Project Overview

Walle is a semi-humanoid robot equipped with:

* **Two hands**: Each hand has two actuators, allowing for basic manipulation tasks.
* **Two wheels**: For movement and navigation.
* **Two actuators for the head**: Enabling head movements for interaction.

The robot's control system uses:

* **Reinforcement learning**: To learn and adapt to its environment.
* **OpenAI voice-to-text**: To process voice commands from the user.
* **ChatGPT API**: To make intelligent decisions based on user input and context.

##  Hardware Requirements

* **ESP32 Development Board**
* **Servo Motors** (for hands, head, and wheels)
* **Wheels and Tracks**
* **Power Supply** (battery pack for ESP32 and motors)
* **Miscellaneous Components** (wires, connectors, etc.)

##  Software Requirements

* **Python 3.x**
* **ESP32 Libraries** for microcontroller interfacing
* **Reinforcement Learning Framework** (e.g., stable-baselines3)
* **OpenAI Python SDK** for voice-to-text and ChatGPT API integration
* **Required Python Packages**:

  ```bash
  pip install pyserial numpy opencv-python openai
  ```

## 📁 Project Structure

* `walle_v1/` … `walle_v5/`: Incremental software versions of the robot
* `Test.py`: Script for testing hardware functionality
* `launcher.py`: Main script to launch the robot
* `download_every_2sec.py`: Utility for periodic data downloading
* `WhatsApp Audio Files`: Audio files used for communication/feedback

##  Setup Instructions

1. **Clone the repository**:

   ```bash
   git clone https://github.com/georgeyaccoup/Walle_ESP32.git
   cd Walle_ESP32
   ```

2. **Install Python dependencies**:

   ```bash
   pip install -r requirements.txt
   ```

3. **Set up OpenAI API keys**:

   ```bash
   export OPENAI_API_KEY="your_openai_api_key_here"  # Linux/Mac
   setx OPENAI_API_KEY "your_openai_api_key_here"     # Windows
   ```

4. **Connect hardware**: Connect the ESP32 to servo motors, sensors, and power supply as per the wiring diagram.

5. **Upload firmware to ESP32**: Using Arduino IDE or compatible software.

6. **Run the robot launcher**:

   ```bash
   python launcher.py
   ```

7. **Use voice commands**: Speak commands to Walle. The robot will convert your voice to text, process it via ChatGPT API, and execute intelligent actions accordingly.

##  AI Integration

* **Voice commands**: Users can control Walle using natural language.
* **ChatGPT API**: Processes commands and decides the best course of action.
* **Reinforcement learning**: Optimizes task execution and movement based on experience.



Do you want me to do that?
