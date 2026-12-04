import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_absolute_error, r2_score

data = {
    "Area": [800, 1000, 1200, 1500, 1800, 2000, 2200, 2500, 2800, 3000],
    "Price": [40, 50, 58, 72, 85, 95, 104, 118, 130, 140],
}
area = 1800

df = pd.DataFrame(data)
X = df[["Area"]]
y = df["Price"]

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=1
)

model = LinearRegression().fit(X_train, y_train)
pred = model.predict(X_test)

print("Slope:", round(model.coef_[0], 4))
print("Intercept:", round(model.intercept_, 2))
print("MAE:", round(mean_absolute_error(y_test, pred), 2))
print("R2 score:", round(r2_score(y_test, pred), 3))

new = pd.DataFrame({"Area": [area]})
print("Predicted price for", area, "sq ft:", round(model.predict(new)[0], 2))
