from sklearn.feature_extraction.text import CountVectorizer
from sklearn.naive_bayes import MultinomialNB

emails = [
    "win free cash now",
    "free prize claim now",
    "urgent offer claim cash",
    "congratulations you won a free prize",
    "meeting at ten tomorrow",
    "please send the report",
    "lunch with the team today",
    "class test on monday",
]
labels = ["spam", "spam", "spam", "spam", "ham", "ham", "ham", "ham"]
new_emails = ["free prize waiting for you", "meeting at ten tomorrow", "claim cash now"]

cv = CountVectorizer()
X = cv.fit_transform(emails)

model = MultinomialNB().fit(X, labels)

predictions = model.predict(cv.transform(new_emails))
for email, label in zip(new_emails, predictions):
    print(email, "->", label)
