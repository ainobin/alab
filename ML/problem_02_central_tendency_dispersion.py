import statistics as st

data = [12, 15, 12, 18, 20, 15, 22, 15, 18, 25]

print("Mean:", st.mean(data))
print("Median:", st.median(data))
print("Mode:", st.mode(data))
print("Variance:", round(st.variance(data), 2))
print("Standard Deviation:", round(st.stdev(data), 2))
