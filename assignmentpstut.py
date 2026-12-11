
import sys
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from scipy import stats

rng = np.random.default_rng(42)

if len(sys.argv) >= 3:
    data = pd.read_csv(sys.argv[1])[sys.argv[2]].dropna().to_numpy(float)
    label = sys.argv[2]
else:
    data = rng.exponential(scale=50_000, size=5000) + 20_000
    label = "Annual salary (synthetic, skewed)"

mu, sigma = data.mean(), data.std(ddof=0)
print(f"Dataset: {label}")
print(f"N = {len(data)} | population mean = {mu:,.2f} | population SD = {sigma:,.2f}")
print(f"Population skewness = {stats.skew(data):.2f}\n")


n_sims = 5000
sample_sizes = [2, 5, 30, 100]
sampling = {}
for n in sample_sizes:
    sampling[n] = np.array([rng.choice(data, size=n, replace=True).mean()
                            for _ in range(n_sims)])

print("Sampling distribution of the mean (5000 resamples each)")
print(f"{'n':>5} {'mean of means':>15} {'SD of means':>13} {'theory SE':>11} {'skew':>7}")
for n, m in sampling.items():
    print(f"{n:>5} {m.mean():>15,.1f} {m.std(ddof=1):>13,.1f} "
          f"{sigma/np.sqrt(n):>11,.1f} {stats.skew(m):>7.2f}")


fig, axes = plt.subplots(2, 3, figsize=(15, 8))
axes = axes.ravel()
axes[0].hist(data, bins=50, color="#888", edgecolor="white")
axes[0].axvline(mu, color="red", ls="--", label=f"μ = {mu:,.0f}")
axes[0].set_title("Population (skewed)")
axes[0].legend()

for ax, n in zip(axes[1:5], sample_sizes):
    m = sampling[n]
    ax.hist(m, bins=50, density=True, color="#4C78A8", edgecolor="white", alpha=.85)
    xs = np.linspace(m.min(), m.max(), 300)
    ax.plot(xs, stats.norm.pdf(xs, mu, sigma / np.sqrt(n)), "r-", lw=2,
            label="Normal(μ, σ/√n)")
    ax.axvline(mu, color="k", ls="--", lw=1)
    ax.set_title(f"Sample means, n = {n}")
    ax.legend(fontsize=8)

stats.probplot(sampling[30], dist="norm", plot=axes[5])
axes[5].set_title("Q-Q plot of means (n = 30)")
fig.suptitle("Central Limit Theorem: means become normal as n grows", fontsize=15)
fig.tight_layout()
fig.savefig("clt_sampling_distributions.png", dpi=130)


n = 50
sample = rng.choice(data, size=n, replace=False)
xbar, s = sample.mean(), sample.std(ddof=1)
se = s / np.sqrt(n)
tcrit = stats.t.ppf(0.975, df=n - 1)
lo, hi = xbar - tcrit * se, xbar + tcrit * se
print(f"\nOne sample (n={n}): mean = {xbar:,.2f}, s = {s:,.2f}, SE = {se:,.2f}")
print(f"t* = {tcrit:.3f}  ->  95% CI = ({lo:,.2f}, {hi:,.2f})")
print(f"True population mean {mu:,.2f} inside CI? {lo <= mu <= hi}")


n_ci = 100
covered, intervals = 0, []
for _ in range(1000):
    smp = rng.choice(data, size=n_ci, replace=False)
    m, se_ = smp.mean(), smp.std(ddof=1) / np.sqrt(n_ci)
    t_ = stats.t.ppf(0.975, n_ci - 1)
    l, h = m - t_ * se_, m + t_ * se_
    intervals.append((l, h))
    covered += (l <= mu <= h)
print(f"\nCoverage check: {covered}/1000 intervals (n={n_ci}) contained μ "
      f"= {covered/10:.1f}%")

fig2, (a1, a2) = plt.subplots(1, 2, figsize=(15, 6))
m30 = sampling[30]
a1.hist(m30, bins=50, density=True, color="#4C78A8", edgecolor="white", alpha=.85)
a1.axvline(mu, color="k", ls="--", label="True mean μ")
a1.axvline(xbar, color="orange", lw=2, label="Our sample mean")
a1.axvspan(lo, hi, color="orange", alpha=.25, label="Our 95% CI")
a1.set_title("Sampling distribution (n=30) with our CI")
a1.legend()

for i, (l, h) in enumerate(intervals[:50]):
    ok = l <= mu <= h
    a2.plot([l, h], [i, i], color="#2ca02c" if ok else "#d62728", lw=2)
a2.axvline(mu, color="k", ls="--")
a2.set_title("50 repeated 95% CIs (red = missed μ)")
a2.set_yticks([])
fig2.tight_layout()
fig2.savefig("confidence_interval.png", dpi=130)
print("\nSaved: clt_sampling_distributions.png, confidence_interval.png")