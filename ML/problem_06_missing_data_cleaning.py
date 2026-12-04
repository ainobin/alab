import pandas as pd

data = {
    "Name": ['Rafi', 'Mim', 'Sajid', 'Tasnim', 'Arif', 'Nila', 'Karim', 'Sumi'],
    "Age": [22, None, 23, 21, None, 22, 24, 21],
    "CGPA": [3.4, 3.8, None, 3.1, 3.6, None, 2.9, 3.5],
    "Department": ['CSE', 'EEE', None, 'BBA', 'CSE', 'EEE', None, 'CSE'],
}

df = pd.DataFrame(data)

print("Missing values:")
print(df.isnull().sum())

print("After dropping rows with missing values:")
print(df.dropna())

df["Age"] = df["Age"].fillna(df["Age"].mean())
df["CGPA"] = df["CGPA"].fillna(df["CGPA"].median())
df["Department"] = df["Department"].fillna(df["Department"].mode()[0])

print("After filling missing values:")
print(df)
