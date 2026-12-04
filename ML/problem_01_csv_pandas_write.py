import csv
import pandas as pd

data = [
    ["ID", "Name", "Age", "Marks"],
    [1, "Rafi", 22, 78],
    [2, "Mim", 21, 85],
    [3, "Sajid", 23, 66],
    [4, "Tasnim", 22, 92],
    [5, "Arif", 24, 74],
]

with open("students_csv.csv", "w", newline="") as f:
    csv.writer(f).writerows(data)

df = pd.DataFrame(data[1:], columns=data[0])
df.to_csv("students_pandas.csv", index=False)

print("Using csv module:")
with open("students_csv.csv") as f:
    print(f.read())

print("Using pandas:")
print(pd.read_csv("students_pandas.csv"))
