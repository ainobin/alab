from nltk.tokenize import word_tokenize, sent_tokenize
from nltk.corpus import stopwords

text = "Jatiya Kabi Kazi Nazrul Islam University is located in Trishal, Mymensingh. It is a public university. Students study computer science here."

sentences = sent_tokenize(text)
print("Sentences:")
for s in sentences:
    print(" ", s)

tokens = word_tokenize(text)
print("\nTokens:", tokens)

stop_words = set(stopwords.words("english"))
filtered = [w for w in tokens if w.lower() not in stop_words and w.isalnum()]

print("\nAfter stop word removal:", filtered)
print("\nTotal tokens:", len(tokens))
print("After removal:", len(filtered))
