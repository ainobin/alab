from gtts import gTTS

text = "Jatiya Kabi Kazi Nazrul Islam University is located in Trishal, Mymensingh."

tts = gTTS(text=text, lang="en")
tts.save("output.mp3")
print("Audio saved as output.mp3")
