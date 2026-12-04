import os
import subprocess
import speech_recognition as sr

if not os.path.exists("output.mp3"):
    from gtts import gTTS
    gTTS("Jatiya Kabi Kazi Nazrul Islam University is located in Trishal, Mymensingh.", lang="en").save("output.mp3")

subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", "output.mp3", "output.wav"], check=True)

recognizer = sr.Recognizer()
with sr.AudioFile("output.wav") as source:
    audio = recognizer.record(source)

try:
    print("Converted Text:", recognizer.recognize_google(audio))
except sr.UnknownValueError:
    print("Speech could not be understood")
except sr.RequestError as e:
    print("Could not reach Google service:", e)
