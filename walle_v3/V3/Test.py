import whisper

def transcribe_audio(file_path):
    # Load the Whisper model (small = faster, base/medium/large = more accurate)
    model = whisper.load_model("small")
    
    print("Transcribing... please wait")
    result = model.transcribe(file_path)
    
    print("Transcription result:")
    print(result["text"])

# Example: change this to your audio file path
file_path = "d:/San3a Tech/wale/code/test.wav"
transcribe_audio(file_path)
