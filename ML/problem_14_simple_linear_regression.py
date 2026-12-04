import pandas as pd
from sklearn.linear_model import LinearRegression

data = {
    "Experience": [1, 2, 3, 4, 5, 6, 7, 8, 9, 10],
    "Salary": [30, 35, 41, 46, 52, 58, 63, 70, 75, 82],
}
years = 12

df = pd.DataFrame(data)
X = df[["Experience"]]
y = df["Salary"]

model = LinearRegression().fit(X, y)

print("Slope:", round(model.coef_[0], 2))
print("Intercept:", round(model.intercept_, 2))
print("R2 score:", round(model.score(X, y), 3))

new = pd.DataFrame({"Experience": [years]})
print("Predicted salary for", years, "years:", round(model.predict(new)[0], 2))
