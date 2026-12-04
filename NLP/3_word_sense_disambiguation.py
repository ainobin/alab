from nltk.tokenize import word_tokenize
from nltk.wsd import lesk

tests = [
    ("bank", "I went to the bank to deposit my money"),
    ("bank", "We sat on the bank of the river and fished"),
    ("bat", "He hit the ball with a cricket bat"),
    ("bat", "A bat flew out of the cave at night"),
    ("bass", "He plays the bass guitar in a band"),
    ("spring", "Flowers bloom in spring"),
    ("date", "What is the date of the exam today"),
]

for word, sentence in tests:
    sense = lesk(word_tokenize(sentence), word)
    print("Sentence  :", sentence)
    print("Word      :", word)
    if sense:
        print("Sense     :", sense.name())
        print("Meaning   :", sense.definition())
    else:
        print("Sense     : not found")
    print()
