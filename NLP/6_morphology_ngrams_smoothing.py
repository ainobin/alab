from nltk.corpus import wordnet
from nltk.tokenize import word_tokenize
from nltk.util import ngrams
from nltk.lm import Laplace
from nltk.lm.preprocessing import padded_everygram_pipeline
from collections import Counter

words = ["running", "flies", "studies", "better", "cars", "played"]

print("Morphological Analysis")
for w in words:
    print(w, "->", wordnet.morphy(w))

text = "natural language processing is fun and natural language is human language"
tokens = word_tokenize(text)

print("\nBigrams :", list(ngrams(tokens, 2)))
print("Trigrams:", list(ngrams(tokens, 3)))
print("Bigram counts:", Counter(ngrams(tokens, 2)).most_common(3))

train, vocab = padded_everygram_pipeline(2, [tokens])
model = Laplace(2)
model.fit(train, vocab)

print("\nSmoothing (Laplace / Add-one)")
print("P(language | natural) =", round(model.score("language", ["natural"]), 4))
print("P(language | human)   =", round(model.score("language", ["human"]), 4))
print("P(fun | human) (unseen pair) =", round(model.score("fun", ["human"]), 4))
