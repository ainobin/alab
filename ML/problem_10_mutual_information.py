import pandas as pd
from sklearn.feature_selection import mutual_info_classif

data = {
    "Study": [1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0],
    "Attendance": [1, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1, 0],
    "Internet": [1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1],
    "PartTimeJob": [0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 1, 1, 0, 1, 0, 0],
    "Result": [1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 0],
}

df = pd.DataFrame(data)
X = df.drop("Result", axis=1)
y = df["Result"]

scores = mutual_info_classif(X, y, discrete_features=True)
result = pd.DataFrame({"Feature": X.columns, "Mutual Information": scores.round(3)})
print(result.sort_values("Mutual Information", ascending=False))
