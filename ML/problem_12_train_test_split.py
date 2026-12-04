import pandas as pd
from sklearn.model_selection import train_test_split

data = {
    "Hours": [1, 2, 3, 4, 5, 6, 7, 8, 9, 10],
    "Result": [0, 0, 0, 0, 1, 0, 1, 1, 1, 1],
}

df = pd.DataFrame(data)
X = df[["Hours"]]
y = df["Result"]

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

print("Training samples:", len(X_train))
print("Testing samples:", len(X_test))
print("Training hours:", X_train["Hours"].tolist())
print("Testing hours:", X_test["Hours"].tolist())
