import nltk
from nltk.stem import WordNetLemmatizer, PorterStemmer

lemmatizer = WordNetLemmatizer()
stemmer = PorterStemmer()


def analyze(word):
    tag = nltk.pos_tag([word])[0][1]
    print("Word    :", word)
    print("POS     :", tag)
    print("Length  :", len(word))
    print("Stem    :", stemmer.stem(word))
    print("Lemma   :", lemmatizer.lemmatize(word, "v"))


def generate(root):
    print("Root    :", root)
    print("Plural/3rd person :", root + "s")
    print("Past tense        :", root + "ed")
    print("Continuous        :", root + "ing")
    print("Agent noun        :", root + "er")


print("Word Analysis")
for w in ["running", "happily", "studies"]:
    analyze(w)
    print()

print("Word Generation")
for r in ["play", "walk", "work"]:
    generate(r)
    print()
