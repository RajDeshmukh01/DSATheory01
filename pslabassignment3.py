import math
import numpy as np
import matplotlib.pyplot as plt
from scipy.stats import binom


def calculate_probability(trials, successes, probability):
    if not 0 <= probability <= 1:
        raise ValueError("Probability must be between 0 and 1.")
    if successes < 0 or successes > trials:
        return 0.0

    failure_probability = 1 - probability
    return (
        math.comb(trials, successes)
        * probability ** successes
        * failure_probability ** (trials - successes)
    )


def calculate_at_least(trials, minimum_successes, probability):
    return sum(
        calculate_probability(trials, successes, probability)
        for successes in range(minimum_successes, trials + 1)
    )


number_of_packets = 20
delivery_probability = 0.9

exactly_17 = calculate_probability(number_of_packets, 17, delivery_probability)
at_least_18 = calculate_at_least(number_of_packets, 18, delivery_probability)

print("Network packet results:")
print(f"P(exactly 17 delivered) = {exactly_17:.6f}")
print(f"P(at least 18 delivered) = {at_least_18:.6f}")

number_of_tests = 12
bug_probability = 0.15

exactly_3_bugs = calculate_probability(number_of_tests, 3, bug_probability)

print("\nSoftware testing result:")
print(f"P(exactly 3 detections) = {exactly_3_bugs:.6f}")
print(
    "Interpretation: There is approximately a "
    f"{exactly_3_bugs * 100:.2f}% chance of detecting the bug "
    "in exactly 3 of the 12 test cases."
)

scipy_exact_17 = binom.pmf(17, number_of_packets, delivery_probability)
scipy_at_least_18 = binom.sf(17, number_of_packets, delivery_probability)
scipy_exact_3 = binom.pmf(3, number_of_tests, bug_probability)

print("\nSciPy validation:")
print(f"P(exactly 17 delivered) = {scipy_exact_17:.6f}")
print(f"P(at least 18 delivered) = {scipy_at_least_18:.6f}")
print(f"P(exactly 3 detections) = {scipy_exact_3:.6f}")

packet_values = np.arange(number_of_packets + 1)
packet_probabilities = [
    calculate_probability(number_of_packets, value, delivery_probability)
    for value in packet_values
]

test_values = np.arange(number_of_tests + 1)
test_probabilities = [
    calculate_probability(number_of_tests, value, bug_probability)
    for value in test_values
]

figure, axes = plt.subplots(1, 2, figsize=(14, 5))

axes[0].bar(packet_values, packet_probabilities, color="steelblue")
axes[0].set_title("Packets Successfully Delivered")
axes[0].set_xlabel("Number of Successful Deliveries")
axes[0].set_ylabel("Probability")
axes[0].grid(axis="y", alpha=0.3)

axes[1].bar(test_values, test_probabilities, color="darkorange")
axes[1].set_title("Bug Detections in Test Cases")
axes[1].set_xlabel("Number of Detections")
axes[1].set_ylabel("Probability")
axes[1].grid(axis="y", alpha=0.3)

plt.tight_layout()
plt.show()