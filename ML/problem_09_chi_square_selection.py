import pandas as pd
from sklearn.feature_selection import chi2, SelectKBest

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

scores, p_values = chi2(X, y)
result = pd.DataFrame({"Feature": X.columns, "Chi2": scores.round(2), "P-value": p_values.round(3)})
print(result)

selector = SelectKBest(chi2, k=2).fit(X, y)
print("Top 2 features:", list(X.columns[selector.get_support()]))
