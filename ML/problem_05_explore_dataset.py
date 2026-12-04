import pandas as pd

data = {
    "Name": ['Rafi', 'Mim', 'Sajid', 'Tasnim', 'Arif', 'Nila', 'Karim', 'Sumi'],
    "Age": [22, 21, 23, None, 24, 22, 23, 21],
    "Department": ['CSE', 'EEE', 'CSE', 'BBA', 'CSE', 'EEE', 'BBA', 'CSE'],
    "CGPA": [3.4, 3.8, None, 3.1, 3.6, 3.9, 2.9, 3.5],
}

df = pd.DataFrame(data)

print(df.head())
print("Shape:", df.shape)
df.info()
print(df.describe())
print(df.isnull().sum())
print(df["Department"].value_counts())
