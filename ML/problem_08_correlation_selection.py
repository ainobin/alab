import pandas as pd

data = {
    "Hours": [2, 4, 6, 8, 3, 5, 7, 9, 1, 10],
    "Attendance": [60, 70, 75, 90, 65, 80, 85, 95, 50, 98],
    "Sleep": [7, 6, 8, 5, 6, 7, 5, 6, 8, 7],
    "Marks": [45, 55, 65, 80, 50, 70, 75, 88, 40, 92],
}

df = pd.DataFrame(data)

corr = df.corr()["Marks"].drop("Marks")
print("Correlation with Marks:")
print(corr.round(2))

selected = corr[corr.abs() > 0.5].index.tolist()
print("Selected features:", selected)
