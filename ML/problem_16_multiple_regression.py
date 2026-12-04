import pandas as pd
from sklearn.linear_model import LinearRegression

data = {
    "StudyHours": [2, 3, 4, 5, 6, 7, 8, 3, 5, 6, 4, 7],
    "Attendance": [60, 65, 70, 75, 80, 85, 90, 70, 85, 75, 60, 95],
    "SleepHours": [6, 7, 6, 8, 7, 6, 7, 5, 8, 7, 6, 8],
    "Score": [46, 54, 66, 71, 79, 88, 93, 52, 76, 76, 55, 92],
}
student = {"StudyHours": [6], "Attendance": [85], "SleepHours": [7]}

df = pd.DataFrame(data)
X = df[["StudyHours", "Attendance", "SleepHours"]]
y = df["Score"]

model = LinearRegression().fit(X, y)

for name, coef in zip(X.columns, model.coef_):
    print(name, "coefficient:", round(coef, 2))
print("Intercept:", round(model.intercept_, 2))
print("R2 score:", round(model.score(X, y), 3))

new = pd.DataFrame(student)
print("Predicted score:", round(model.predict(new)[0], 1))
