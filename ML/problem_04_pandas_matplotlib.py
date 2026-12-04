import pandas as pd
import matplotlib.pyplot as plt

data = {
    "Name": ['Rafi', 'Mim', 'Sajid', 'Tasnim', 'Arif'],
    "Age": [22, 21, 23, 22, 24],
    "Marks": [78, 85, 66, 92, 74],
}

df = pd.DataFrame(data)

print(df)
print(df.describe())

plt.bar(df["Name"], df["Marks"])
plt.xlabel("Name")
plt.ylabel("Marks")
plt.title("Marks of Students")
plt.savefig("marks_chart.png")
plt.show()
