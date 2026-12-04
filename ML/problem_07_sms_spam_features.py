import re
import pandas as pd
from sklearn.feature_extraction.text import CountVectorizer

data = {
    "Message": ['Are we meeting today?', 'Send me the notes, please.',
        'See you in class tomorrow!', 'WIN a FREE cash prize now!!!',
        'Claim your free prize today!', 'URGENT: claim free cash now!'],
    "Label": ['ham', 'ham', 'ham', 'spam', 'spam', 'spam'],
}

df = pd.DataFrame(data)

df["Clean"] = df["Message"].apply(lambda t: re.sub(r"[^a-z ]", "", t.lower()))
df["Length"] = df["Message"].apply(len)
df["Words"] = df["Clean"].apply(lambda t: len(t.split()))
print(df[["Label", "Clean", "Length", "Words"]])

cv = CountVectorizer(stop_words="english")
bow = cv.fit_transform(df["Clean"])
print(pd.DataFrame(bow.toarray(), columns=cv.get_feature_names_out()).to_string())
