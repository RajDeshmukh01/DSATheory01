

import numpy as np                    # numbers, random sampling, mean/std
import pandas as pd                   # reading CSV files (used if you have your own dataset)
import matplotlib.pyplot as plt    
from scipy import stats               

rng = np.random.default_rng(42)       # random number generator; seed 42 makes results repeatable

# ---------- STEP 1: GET THE DATASET (our "population") ----------
USE_OWN_FILE = False                  # change to True to use your own CSV
if USE_OWN_FILE:
    df = pd.read_csv("mydata.csv")                # load the CSV into a table
    data = df["column_name"].dropna().to_numpy()  # take one column, drop blanks, make it an array
else:
    data = rng.exponential(scale=50, size=5000)   # make 5000 skewed values (mean about 50)

pop_mean = data.mean()                # average of the whole dataset = "true" population mean
pop_std = data.std(ddof=0)            # population standard deviation (ddof=0 divides by N)
print("Population mean:", round(pop_mean, 2))     # show the true mean
print("Population std :", round(pop_std, 2))      # show the true spread
print("Skewness       :", round(stats.skew(data), 2))  # >0 means long right tail (not normal)

# ---------- STEP 2: BUILD THE SAMPLING DISTRIBUTION OF SAMPLE MEANS ----------
n_repeats = 5000                      # how many random samples we draw for each sample size
sample_sizes = [2, 5, 30, 100]        # different sample sizes, to watch the CLT kick in
sampling_dists = {}                   # dictionary to store the list of means for each n

for n in sample_sizes:                # loop over each sample size
    means = []                        # empty list to collect sample means for this n
    for _ in range(n_repeats):        # repeat 5000 times
        sample = rng.choice(data, size=n, replace=True)  # randomly pick n values from the data
        means.append(sample.mean())   # compute that sample's mean and store it
    means = np.array(means)           # convert list to a numpy array for easy math
    sampling_dists[n] = means         # save it under the key n
    print(f"n={n}: mean of means={means.mean():.2f}, "          # centre of the sampling distribution
          f"SD of means={means.std(ddof=1):.2f}, "              # its spread (the standard error)
          f"theory sigma/sqrt(n)={pop_std/np.sqrt(n):.2f}")     # what the CLT says the spread should be

# ---------- STEP 3: VISUALISE THE CLT ----------
fig, axes = plt.subplots(1, 5, figsize=(22, 4))   # one row of 5 empty plots

axes[0].hist(data, bins=50, color="gray")          # plot 1: histogram of the original data
axes[0].axvline(pop_mean, color="red", ls="--")    # dashed red line at the population mean
axes[0].set_title("Original data (skewed)")        # title of plot 1

for ax, n in zip(axes[1:], sample_sizes):          # pair the other 4 plots with the 4 sample sizes
    m = sampling_dists[n]                          # get the sample means for this n
    ax.hist(m, bins=50, density=True, color="tab:blue", alpha=0.8)  # histogram scaled to area 1
    xs = np.linspace(m.min(), m.max(), 300)        # 300 evenly spaced x values across the range
    ax.plot(xs, stats.norm.pdf(xs, pop_mean, pop_std/np.sqrt(n)), "r-", lw=2)  # normal curve the CLT predicts
    ax.axvline(pop_mean, color="black", ls="--")   # line at the true mean
    ax.set_title(f"Sample means, n = {n}")         # title showing the sample size

plt.suptitle("CLT: sample means become normal as n grows")  # overall title
plt.tight_layout()                                  # stop labels overlapping
plt.savefig("clt_sampling_distributions.png", dpi=150)      # save the figure as an image

fig2, ax2 = plt.subplots(figsize=(5, 5))            # new figure for the Q-Q plot
stats.probplot(sampling_dists[30], dist="norm", plot=ax2)   # Q-Q plot: points on the line = normal
ax2.set_title("Q-Q plot of sample means (n=30)")    # title
plt.savefig("clt_qqplot.png", dpi=150)              # save it

# ---------- STEP 4: 95% CONFIDENCE INTERVAL FROM ONE SAMPLE ----------
n = 50                                              # in real life we only get ONE sample, size 50 here
sample = rng.choice(data, size=n, replace=False)    # draw it (no repeats)
x_bar = sample.mean()                               # sample mean = our best guess of the population mean
s = sample.std(ddof=1)                              # sample std (ddof=1 divides by n-1, corrects bias)
se = s / np.sqrt(n)                                 # standard error = typical error of the sample mean
t_crit = stats.t.ppf(0.975, df=n-1)                 # t value leaving 2.5% in each tail (95% in middle)
margin = t_crit * se                                # margin of error
ci_low, ci_high = x_bar - margin, x_bar + margin    # CI = mean +/- margin of error

print(f"95% CI: ({ci_low:.2f}, {ci_high:.2f})")     # show the interval
print("Contains true mean?", ci_low <= pop_mean <= ci_high)  # check if it caught the true mean

# ---------- STEP 5: WHAT "95% CONFIDENT" MEANS (coverage simulation) ----------
covered = 0                                         # counter for intervals that catch the true mean
fig3, ax3 = plt.subplots(figsize=(8, 7))            # figure for the 100 intervals
for i in range(100):                                # build 100 different CIs
    smp = rng.choice(data, size=n, replace=False)   # new random sample each time
    m_ = smp.mean()                                 # its mean
    se_ = smp.std(ddof=1) / np.sqrt(n)              # its standard error
    lo, hi = m_ - t_crit*se_, m_ + t_crit*se_       # its interval
    hit = lo <= pop_mean <= hi                      # True if the interval contains the true mean
    covered += hit                                  # add 1 to the counter if it did
    ax3.plot([lo, hi], [i, i], color="green" if hit else "red")  # green = caught it, red = missed
ax3.axvline(pop_mean, color="black", ls="--")       # vertical line at the true mean
ax3.set_title(f"{covered} of 100 intervals contain the true mean")  # title with the count
plt.savefig("ci_coverage.png", dpi=150)             # save it
print("Coverage:", covered, "/ 100 (expect about 95)")  # print the final count