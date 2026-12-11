import math
import matplotlib.pyplot as plt
import scipy.stats as stats

# Function to calculate binomial probability without using built-in functions
# Coin toss example where we have to find probability of heads counts

def binomial_probability(n, k, p):
    """Calculate the binomial probability of getting exactly k successes in n trials with success probability p."""
    if k < 0 or k > n:
        raise ValueError("k must be between 0 and n")
    if p < 0 or p > 1:
        raise ValueError("p must be between 0 and 1")

    # Calculate the binomial coefficient (n choose k)
    binom_coeff = math.factorial(n) // (math.factorial(k) * math.factorial(n - k))

    # Calculate the probability
    probability = binom_coeff * (p ** k) * ((1 - p) ** (n - k))

    return probability

# using scipy.stats.binom.pmf for comparison

def binomial_probability_scipy(n, k, p):
    """Calculate the binomial probability using scipy.stats.binom.pmf for comparison."""
    return stats.binom.pmf(k, n, p)


def binomial_coefficients(n):
    """Return the binomial coefficients for the expansion of (x + y)^n."""
    return [math.factorial(n) // (math.factorial(k) * math.factorial(n - k)) for k in range(n + 1)]


def plot_binomial_expansion_and_probabilities(n, p):
    """Plot the binomial expansion coefficients and probability of k heads for n coin tosses."""
    k_values = list(range(n + 1))
    coefficients = binomial_coefficients(n)
    probabilities = [binomial_probability(n, k, p) for k in k_values]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 5))

    ax1.bar(k_values, coefficients, color="steelblue", edgecolor="black", alpha=0.8)
    ax1.set_title(f"Binomial Expansion Coefficients for n={n}")
    ax1.set_xlabel("k")
    ax1.set_ylabel("Coefficient C(n, k)")
    ax1.set_xticks(k_values)
    ax1.grid(axis="y", alpha=0.3)

    ax2.bar(k_values, probabilities, color="orange", edgecolor="black", alpha=0.8)
    ax2.plot(k_values, probabilities, marker="o", color="black")
    ax2.set_title(f"Probability of k Heads in {n} Tosses (p={p})")
    ax2.set_xlabel("Number of heads")
    ax2.set_ylabel("Probability")
    ax2.set_xticks(k_values)
    ax2.grid(axis="y", alpha=0.3)

    for k, prob in zip(k_values, probabilities):
        ax2.text(k, prob + 0.01, f"{prob:.3f}", ha="center", va="bottom", fontsize=8)

    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    n = 5
    p = 0.5

    print("Binomial probabilities for getting heads:")
    for k in range(n + 1):
        print(f"Heads = {k}: {binomial_probability(n, k, p):.4f}")

    plot_binomial_expansion_and_probabilities(n, p)
