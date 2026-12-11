import math
import numpy as np
import matplotlib.pyplot as plt


def normal_pdf(x, mean, std):
    return (
        1 / (std * math.sqrt(2 * math.pi))
        * math.exp(-0.5 * ((x - mean) / std) ** 2)
    )


def normal_cdf(x, mean, std):
    return 0.5 * (1 + math.erf((x - mean) / (std * math.sqrt(2))))


def get_result(x, mean, std):
    pdf = normal_pdf(x, mean, std)
    below = normal_cdf(x, mean, std)
    above = 1 - below

    print(f"\nFor marks x = {x:.2f}:")
    print(f"P(X = x) PDF: {pdf:.6f} ({pdf * 100:.4f}%)")
    print(f"P(X < x): {below:.6f} ({below * 100:.2f}%)")
    print(f"P(X > x): {above:.6f} ({above * 100:.2f}%)")


mean = 50
std = 15
marks = np.random.normal(mean, std, 100)
marks = np.clip(marks, 0, 100)

densities = [normal_pdf(mark, mean, std) for mark in marks]

print("Generated marks:")
for number, mark in enumerate(marks, 1):
    print(f"Student {number}: {mark:.2f}, PDF: {densities[number - 1]:.6f}")

plt.figure(figsize=(10, 6))
plt.scatter(range(1, 101), densities, color="blue")
plt.xlabel("Student Number")
plt.ylabel("Normal Distribution PDF")
plt.title("Normal Distribution PDF for Student Marks")
plt.grid(True, alpha=0.3)
plt.show()

while True:
    try:
        x = float(input("\nEnter marks between 0 and 100: "))

        if 0 <= x <= 100:
            get_result(x, mean, std)
            break

        print("Marks must be between 0 and 100.")

    except ValueError:
        print("Please enter a valid number.")