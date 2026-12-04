import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from sklearn.linear_model import LogisticRegression
from sklearn.neighbors import KNeighborsClassifier
from sklearn.tree import DecisionTreeClassifier
from sklearn.ensemble import RandomForestClassifier
from sklearn.svm import SVC
from sklearn.metrics import accuracy_score

data = {
    "Hours": [6.0, 7.4, 3.6, 5.6, 9.0, 9.1, 2.1, 2.9, 1.5, 5.0, 1.3, 5.1, 6.8, 3.5,
        7.1, 6.3, 1.2, 6.0, 3.3, 4.7, 3.6, 7.2, 5.0, 2.4, 5.9, 8.0, 3.8, 3.0, 4.5,
        9.4],
    "Attendance": [78, 50, 50, 91, 68, 87, 57, 87, 96, 83, 99, 51, 71, 60, 93, 86,
        85, 77, 66, 66, 82, 66, 68, 61, 82, 81, 63, 87, 80, 98],
    "PreviousScore": [73, 92, 89, 90, 42, 68, 76, 66, 80, 84, 88, 50, 94, 88, 76, 67,
        89, 61, 89, 80, 79, 69, 72, 88, 49, 73, 87, 64, 51, 60],
    "Result": [1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1,
        0, 0, 1, 0, 0, 0, 1],
}

df = pd.DataFrame(data)
print("Missing values:", df.isnull().sum().sum())

X = df[["Hours", "Attendance", "PreviousScore"]]
y = df["Result"]
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.3, random_state=42, stratify=y
)

scaler = StandardScaler()
X_train = scaler.fit_transform(X_train)
X_test = scaler.transform(X_test)

models = {
    "Logistic Regression": LogisticRegression(),
    "KNN": KNeighborsClassifier(n_neighbors=3),
    "Decision Tree": DecisionTreeClassifier(random_state=0),
    "Random Forest": RandomForestClassifier(random_state=0),
    "SVM": SVC(),
}

results = {}
for name, model in models.items():
    model.fit(X_train, y_train)
    results[name] = accuracy_score(y_test, model.predict(X_test))
    print(f"{name:20} {results[name]:.2f}")

print("Best model:", max(results, key=results.get))
