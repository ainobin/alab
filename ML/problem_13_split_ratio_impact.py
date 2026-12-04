import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score

data = {
    "Hours": [1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 3, 5, 7, 9],
    "Attendance": [59, 65, 54, 98, 98, 85, 84, 99, 60, 58, 96, 94, 91, 98, 96, 86,
        88, 70, 70, 62],
    "Result": [0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1],
}

df = pd.DataFrame(data)
X = df[["Hours", "Attendance"]]
y = df["Result"]

for size in [0.1, 0.2, 0.3, 0.4, 0.5]:
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=size, random_state=1
    )
    model = LogisticRegression().fit(X_train, y_train)
    acc = accuracy_score(y_test, model.predict(X_test))
    print(f"Test size {size}: train={len(X_train)}, test={len(X_test)}, accuracy={acc:.2f}")
