import pandas as pd
from sklearn.preprocessing import MinMaxScaler

data = {
    "Age": [18, 25, 32, 40, 50],
    "Salary": [20000, 35000, 50000, 80000, 120000],
    "Experience": [0, 3, 8, 15, 25],
}

df = pd.DataFrame(data)
scaled = MinMaxScaler().fit_transform(df)

print("Original data:")
print(df)

print("Scaled data:")
print(pd.DataFrame(scaled, columns=df.columns).round(2))
