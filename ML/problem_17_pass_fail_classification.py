import pandas as pd
from sklearn.linear_model import LogisticRegression

data = {
    "Hours": [1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 8, 9],
    "Result": [0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1],
}
new_hours = [2, 5, 8]

df = pd.DataFrame(data)
X = df[["Hours"]]
y = df["Result"]

model = LogisticRegression().fit(X, y)
print("Training accuracy:", round(model.score(X, y), 2))

new = pd.DataFrame({"Hours": new_hours})
for h, p in zip(new_hours, model.predict(new)):
    print(h, "hours of study ->", "Pass" if p == 1 else "Fail")
