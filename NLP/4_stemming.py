from nltk.stem import PorterStemmer, LancasterStemmer, SnowballStemmer

porter = PorterStemmer()
lancaster = LancasterStemmer()
snowball = SnowballStemmer("english")

words = ["running", "flies", "happily", "studies", "connection", "easily", "generously", "played", "better", "cars"]

print("Word | Porter | Lancaster | Snowball")
print("-" * 45)
for w in words:
    print(w, "|", porter.stem(w), "|", lancaster.stem(w), "|", snowball.stem(w))
