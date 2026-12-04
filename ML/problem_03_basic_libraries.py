import statistics
import math
import numpy as np
from scipy import stats

data = [4, 8, 15, 16, 23, 42, 8]

print("Mean:", statistics.mean(data))
print("Median:", statistics.median(data))

print("Square root of 49:", math.sqrt(49))
print("Factorial of 5:", math.factorial(5))

arr = np.array(data)
print("NumPy mean:", np.mean(arr))
print("NumPy standard deviation:", round(np.std(arr), 2))
print("Sorted array:", np.sort(arr))

print("SciPy mode:", stats.mode(arr).mode)
print("SciPy skewness:", round(stats.skew(arr), 2))
