import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, confusion_matrix

data = {
    "Age": [38, 55, 40, 61, 43, 54, 56, 45, 62, 48, 44, 50, 64, 69, 53, 49, 64, 44,
        39, 42],
    "BloodPressure": [169, 152, 151, 136, 112, 148, 119, 147, 156, 127, 153, 125,
        138, 137, 153, 132, 141, 130, 155, 131],
    "Cholesterol": [252, 272, 208, 275, 227, 190, 244, 187, 225, 182, 218, 251, 275,
        216, 300, 269, 240, 282, 271, 248],
    "HeartDisease": [1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0],
}
patient = {"Age": [58], "BloodPressure": [150], "Cholesterol": [260]}

df = pd.DataFrame(data)
X = df[["Age", "BloodPressure", "Cholesterol"]]
y = df["HeartDisease"]

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.25, random_state=1
)

model = LogisticRegression(max_iter=1000).fit(X_train, y_train)
pred = model.predict(X_test)

print("Accuracy:", accuracy_score(y_test, pred))
print("Confusion matrix:")
print(confusion_matrix(y_test, pred))

new = pd.DataFrame(patient)
print("Heart disease predicted:", "Yes" if model.predict(new)[0] == 1 else "No")
