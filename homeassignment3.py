"""
Central Limit Theorem + 95% Confidence Interval demo
-----------------------------------------------------
1. Treat a (skewed) dataset as the population.
2. Draw thousands of random samples -> sampling distribution of the sample mean.
3. Show the CLT: the distribution of sample means becomes normal as n grows.
4. Build a 95% CI from ONE sample, then check how often such CIs catch the true mean.

Run:  python clt_confidence_interval.py
Needs: numpy, scipy, matplotlib  (pandas only if you load your own CSV)
"""

import numpy as np
import matplotlib.pyplot as plt
from scipy import stats

SEED = 42
N_SAMPLES = 5_000
SAMPLE_SIZES = [2, 5, 30, 100, 500]
CI_SAMPLE_SIZE = 30
CONFIDENCE = 0.95
N_CI_TRIALS = 1_000

CSV_PATH = None
CSV_COLUMN = None

rng = np.random.default_rng(SEED)


def load_data(path=None, column=None):
    """Load a numeric column from a CSV, or make a skewed synthetic dataset."""
    if path is None:
        return rng.exponential(scale=50, size=10_000)
    import pandas as pd
    return pd.read_csv(path)[column].dropna().to_numpy()


def sample_means(data, sample_size, n_samples):
    """Draw all samples at once (vectorised) and return one mean per sample."""
    samples = rng.choice(data, size=(n_samples, sample_size), replace=True)
    return samples.mean(axis=1)


def confidence_interval(sample, confidence=0.95):
    """t-based confidence interval for the mean, from a single sample."""
    margin = stats.sem(sample) * stats.t.ppf((1 + confidence) / 2, df=len(sample) - 1)
    return sample.mean() - margin, sample.mean() + margin


def ci_coverage(data, sample_size, n_trials, confidence):
    """Build many CIs at once and flag which ones contain the true mean."""
    samples = rng.choice(data, size=(n_trials, sample_size), replace=True)
    means = samples.mean(axis=1)
    sems = samples.std(axis=1, ddof=1) / np.sqrt(sample_size)
    margins = stats.t.ppf((1 + confidence) / 2, df=sample_size - 1) * sems
    lower, upper = means - margins, means + margins
    true_mean = data.mean()
    hit = (lower <= true_mean) & (true_mean <= upper)
    return lower, upper, hit


def plot_clt(data, results):
    """Population + sampling distributions for each sample size, with the CLT normal curve."""
    mu, sigma = data.mean(), data.std()
    fig, axes = plt.subplots(2, 3, figsize=(15, 8))
    axes = axes.ravel()

    axes[0].hist(data, bins=50, color="grey", edgecolor="white")
    axes[0].set_title(f"Population (skewness = {stats.skew(data):.2f})")

    for ax, (n, means) in zip(axes[1:], results.items()):
        ax.hist(means, bins=50, density=True, color="steelblue", edgecolor="white")
        x = np.linspace(means.min(), means.max(), 200)
        ax.plot(x, stats.norm.pdf(x, mu, sigma / np.sqrt(n)), "r-", lw=2, label="Normal (CLT)")
        ax.axvline(mu, color="black", ls="--", lw=1)
        ax.set_title(f"Sample means, n = {n}  (skewness = {stats.skew(means):.2f})")
        ax.legend()

    fig.suptitle("Central Limit Theorem: skewed population -> bell-shaped sample means", fontsize=14)
    fig.tight_layout()
    fig.savefig("clt_sampling_distributions.png", dpi=150, bbox_inches="tight")


def plot_ci(means, lower, upper, hit, true_mean, n):
    """Left: sampling distribution with its middle 95%. Right: first 50 CIs, misses in red."""
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

    ax1.hist(means, bins=50, density=True, color="steelblue", edgecolor="white")
    lo, hi = np.percentile(means, [2.5, 97.5])
    ax1.axvspan(lo, hi, color="orange", alpha=0.25, label="Middle 95% of sample means")
    ax1.axvline(true_mean, color="red", lw=2, label=f"True mean = {true_mean:.1f}")
    ax1.set_title(f"Sampling distribution of the mean (n = {n})")
    ax1.legend()

    k = 50
    colors = np.where(hit[:k], "tab:green", "tab:red")
    ax2.hlines(np.arange(k), lower[:k], upper[:k], colors=colors, lw=2)
    ax2.axvline(true_mean, color="black", ls="--", label="True mean")
    ax2.set_title(f"First {k} CIs: {hit[:k].sum()} caught the true mean (red = missed)")
    ax2.set_xlabel("Value")
    ax2.set_ylabel("Interval number")
    ax2.legend()

    fig.tight_layout()
    fig.savefig("confidence_intervals.png", dpi=150, bbox_inches="tight")


def main():
    data = load_data(CSV_PATH, CSV_COLUMN)
    mu, sigma = data.mean(), data.std()
    print(f"Population: size={len(data)}, mean={mu:.2f}, std={sigma:.2f}, skew={stats.skew(data):.2f}\n")

    results = {n: sample_means(data, n, N_SAMPLES) for n in SAMPLE_SIZES}

    print(f"{'n':>5} | {'mean of means':>13} | {'empirical SE':>12} | {'theory SE':>9} | {'skew':>5}")
    for n, means in results.items():
        print(f"{n:>5} | {means.mean():13.2f} | {means.std(ddof=1):12.2f} | "
              f"{sigma / np.sqrt(n):9.2f} | {stats.skew(means):5.2f}")

    one_sample = rng.choice(data, size=CI_SAMPLE_SIZE, replace=True)
    ci_low, ci_high = confidence_interval(one_sample, CONFIDENCE)
    caught = ci_low <= mu <= ci_high
    print(f"\nOne sample (n={CI_SAMPLE_SIZE}): mean={one_sample.mean():.2f}, "
          f"{CONFIDENCE:.0%} CI = ({ci_low:.2f}, {ci_high:.2f})")
    if caught:
        print(f"This CI contains the true mean ({mu:.2f}).")
    else:
        print(f"This CI missed the true mean ({mu:.2f}) - the ~5% bad-luck case.")

    lower, upper, hit = ci_coverage(data, CI_SAMPLE_SIZE, N_CI_TRIALS, CONFIDENCE)
    print(f"Coverage over {N_CI_TRIALS} CIs: {hit.mean():.1%} (target {CONFIDENCE:.0%})")

    print(f"\nInterpretation: if we repeated this sampling many times, about {CONFIDENCE:.0%} of the "
          f"intervals built this way would contain the true population mean. "
          f"It does NOT mean there is a {CONFIDENCE:.0%} chance this one interval holds it - "
          f"the true mean is fixed; the interval is what changes from sample to sample.")

    plot_clt(data, results)

    if CI_SAMPLE_SIZE in results:
        means_for_ci = results[CI_SAMPLE_SIZE]
    else:
        means_for_ci = sample_means(data, CI_SAMPLE_SIZE, N_SAMPLES)
    plot_ci(means_for_ci, lower, upper, hit, mu, CI_SAMPLE_SIZE)
    plt.show()


if __name__ == "__main__":
    main()
