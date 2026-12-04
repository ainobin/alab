import nltk
from nltk.tokenize import word_tokenize

words = ["The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog", "quickly"]

print("Word | POS Tag")
print("-" * 20)
for w, t in nltk.pos_tag(words):
    print(w, "|", t)

sentence = "Students of JKKNIU are learning natural language processing"
print("\nSentence:", sentence)
print(nltk.pos_tag(word_tokenize(sentence)))

word = input("\nEnter a word: ")
print(word, "->", nltk.pos_tag([word])[0][1])
