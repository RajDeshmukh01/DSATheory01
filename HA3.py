import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from scipy import stats

SEED = 42
ALPHA = 0.05
CONFIDENCE = 0.95
SAMPLE_PER_HOSPITAL = 120
BENCHMARK_SCORE = 7.0
SATISFIED_CUTOFF = 7.0

CSV_PATH = None
HOSPITAL_COL = "hospital"
AGE_COL = "age_group"
SCORE_COL = "satisfaction"

rng = np.random.default_rng(SEED)


def load_survey(path=None):
    if path is not None:
        return pd.read_csv(path).dropna(subset=[HOSPITAL_COL, AGE_COL, SCORE_COL])

    n = 1800
    hospitals = rng.choice(["Hospital A", "Hospital B", "Hospital C"], size=n, p=[0.4, 0.35, 0.25])
    ages = rng.choice(["18-30", "31-45", "46-60", "60+"], size=n, p=[0.2, 0.3, 0.3, 0.2])
    hospital_effect = pd.Series(hospitals).map({"Hospital A": 7.4, "Hospital B": 7.0, "Hospital C": 6.4})
    age_effect = pd.Series(ages).map({"18-30": -0.1, "31-45": 0.0, "46-60": 0.1, "60+": 0.1})
    scores = np.clip(rng.normal(hospital_effect + age_effect, 1.6), 1, 10).round(1)
    return pd.DataFrame({HOSPITAL_COL: hospitals, AGE_COL: ages, SCORE_COL: scores})


def stratified_sample(df, per_group):
    return df.groupby(HOSPITAL_COL, group_keys=False).sample(n=per_group, random_state=SEED)


def mean_ci(values, confidence=CONFIDENCE):
    values = np.asarray(values, dtype=float)
    margin = stats.sem(values) * stats.t.ppf((1 + confidence) / 2, df=len(values) - 1)
    return values.mean(), values.mean() - margin, values.mean() + margin


def verdict(p_value):
    if p_value < ALPHA:
        return "statistically significant"
    return "not statistically significant"


def anova_summary(groups):
    f_stat, p_value = stats.f_oneway(*groups)
    everything = np.concatenate(groups)
    grand_mean = everything.mean()
    ss_between = sum(len(g) * (g.mean() - grand_mean) ** 2 for g in groups)
    ss_total = ((everything - grand_mean) ** 2).sum()
    return f_stat, p_value, ss_between / ss_total


def group_arrays(df, by):
    return {name: part[SCORE_COL].to_numpy() for name, part in df.groupby(by)}


def assumption_checks(groups):
    normal_p = {name: stats.shapiro(values).pvalue for name, values in groups.items()}
    levene_p = stats.levene(*groups.values()).pvalue
    return normal_p, levene_p


def build_report(population, sample):
    lines = []
    add = lines.append

    add("PATIENT SATISFACTION SURVEY - STATISTICAL REPORT")
    add("=" * 60)
    add(f"Significance level (alpha): {ALPHA}   Confidence level: {CONFIDENCE:.0%}\n")

    add("1. DATA AND SAMPLING")
    add(f"Survey responses available: {len(population)}")
    add(f"Stratified random sample: {SAMPLE_PER_HOSPITAL} patients per hospital, total {len(sample)}")
    add("Sample age-group counts: " + ", ".join(f"{k}: {v}" for k, v in sample[AGE_COL].value_counts().sort_index().items()))
    add("")

    add("2. CONFIDENCE INTERVALS FOR MEAN SATISFACTION")
    mean, low, high = mean_ci(sample[SCORE_COL])
    add(f"Overall: mean = {mean:.2f}, {CONFIDENCE:.0%} CI = ({low:.2f}, {high:.2f}), population mean = {population[SCORE_COL].mean():.2f}")
    hospital_groups = group_arrays(sample, HOSPITAL_COL)
    for name, values in hospital_groups.items():
        mean, low, high = mean_ci(values)
        add(f"{name}: mean = {mean:.2f}, CI = ({low:.2f}, {high:.2f})")
    age_groups = group_arrays(sample, AGE_COL)
    for name, values in age_groups.items():
        mean, low, high = mean_ci(values)
        add(f"Age {name}: mean = {mean:.2f}, CI = ({low:.2f}, {high:.2f})")
    add("")

    add("3. ONE-SAMPLE t-TEST AGAINST A BENCHMARK")
    add(f"H0: mean satisfaction = {BENCHMARK_SCORE}   H1: mean satisfaction != {BENCHMARK_SCORE}")
    for name, values in hospital_groups.items():
        t_stat, p_value = stats.ttest_1samp(values, BENCHMARK_SCORE)
        add(f"{name}: t = {t_stat:.3f}, p = {p_value:.4f} -> {verdict(p_value)}")
    add("")

    add("4. TWO-SAMPLE (WELCH) t-TEST: BEST VS WORST HOSPITAL")
    ranked = sorted(hospital_groups, key=lambda k: hospital_groups[k].mean())
    worst, best = ranked[0], ranked[-1]
    t_stat, p_value = stats.ttest_ind(hospital_groups[best], hospital_groups[worst], equal_var=False)
    diff = hospital_groups[best].mean() - hospital_groups[worst].mean()
    pooled_sd = np.sqrt((hospital_groups[best].var(ddof=1) + hospital_groups[worst].var(ddof=1)) / 2)
    add(f"H0: mean({best}) = mean({worst})")
    add(f"Difference = {diff:.2f}, t = {t_stat:.3f}, p = {p_value:.4g}, Cohen's d = {diff / pooled_sd:.2f} -> {verdict(p_value)}")
    add("")

    add("5. ONE-WAY ANOVA: SATISFACTION BY HOSPITAL")
    normal_p, levene_p = assumption_checks(hospital_groups)
    add("Shapiro-Wilk normality p-values: " + ", ".join(f"{k}: {v:.3f}" for k, v in normal_p.items()))
    add(f"Levene equal-variance p-value: {levene_p:.3f}")
    f_stat, p_value, eta_sq = anova_summary(list(hospital_groups.values()))
    add("H0: all hospital means are equal")
    add(f"F = {f_stat:.3f}, p = {p_value:.4g}, eta-squared = {eta_sq:.3f} -> {verdict(p_value)}")
    kw_stat, kw_p = stats.kruskal(*hospital_groups.values())
    add(f"Robustness check (Kruskal-Wallis): H = {kw_stat:.3f}, p = {kw_p:.4g}")
    if p_value < ALPHA:
        add("Tukey HSD post-hoc pairwise comparisons:")
        tukey = stats.tukey_hsd(*hospital_groups.values())
        names = list(hospital_groups)
        for i in range(len(names)):
            for j in range(i + 1, len(names)):
                add(f"  {names[i]} vs {names[j]}: mean diff = {tukey.statistic[i][j]:.2f}, p = {tukey.pvalue[i][j]:.4g} -> {verdict(tukey.pvalue[i][j])}")
    add("")

    add("6. ONE-WAY ANOVA: SATISFACTION BY AGE GROUP")
    normal_p, levene_p = assumption_checks(age_groups)
    add("Shapiro-Wilk normality p-values: " + ", ".join(f"{k}: {v:.3f}" for k, v in normal_p.items()))
    add(f"Levene equal-variance p-value: {levene_p:.3f}")
    f_stat, p_value, eta_sq = anova_summary(list(age_groups.values()))
    add("H0: all age-group means are equal")
    add(f"F = {f_stat:.3f}, p = {p_value:.4g}, eta-squared = {eta_sq:.3f} -> {verdict(p_value)}")
    add("")

    add("7. CHI-SQUARE TEST: SHARE OF SATISFIED PATIENTS BY HOSPITAL")
    satisfied = sample[SCORE_COL] >= SATISFIED_CUTOFF
    table = pd.crosstab(sample[HOSPITAL_COL], satisfied)
    chi2, p_value, dof, _ = stats.chi2_contingency(table)
    rates = satisfied.groupby(sample[HOSPITAL_COL]).mean()
    add("Satisfied (score >= %.1f) rates: " % SATISFIED_CUTOFF + ", ".join(f"{k}: {v:.0%}" for k, v in rates.items()))
    add(f"chi2 = {chi2:.3f}, dof = {dof}, p = {p_value:.4g} -> {verdict(p_value)}")
    add("")

    add("8. CONCLUSION")
    hospital_p = stats.f_oneway(*hospital_groups.values()).pvalue
    age_p = stats.f_oneway(*age_groups.values()).pvalue
    if hospital_p < ALPHA:
        add(f"Hospital differences are {verdict(hospital_p)} (p = {hospital_p:.4g}); we reject H0 and conclude at least one hospital differs in mean satisfaction.")
    else:
        add(f"Hospital differences are {verdict(hospital_p)} (p = {hospital_p:.4g}); we fail to reject H0.")
    if age_p < ALPHA:
        add(f"Age-group differences are {verdict(age_p)} (p = {age_p:.4g}); we reject H0.")
    else:
        add(f"Age-group differences are {verdict(age_p)} (p = {age_p:.4g}); we fail to reject H0, so age does not show a reliable effect on satisfaction.")
    add("Note: a small p-value shows the difference is unlikely to be chance; effect sizes (eta-squared, Cohen's d) show whether it is large enough to matter.")
    return "\n".join(lines)


def plot_results(sample):
    fig, axes = plt.subplots(1, 3, figsize=(17, 5))

    hospitals = sorted(sample[HOSPITAL_COL].unique())
    axes[0].boxplot([sample.loc[sample[HOSPITAL_COL] == h, SCORE_COL] for h in hospitals])
    axes[0].set_xticks(range(1, len(hospitals) + 1), hospitals)
    axes[0].set_title("Satisfaction by hospital")
    axes[0].set_ylabel("Score")

    ages = sorted(sample[AGE_COL].unique())
    axes[1].boxplot([sample.loc[sample[AGE_COL] == a, SCORE_COL] for a in ages])
    axes[1].set_xticks(range(1, len(ages) + 1), ages)
    axes[1].set_title("Satisfaction by age group")

    cis = [mean_ci(sample.loc[sample[HOSPITAL_COL] == h, SCORE_COL]) for h in hospitals]
    means = np.array([c[0] for c in cis])
    errors = np.array([[c[0] - c[1] for c in cis], [c[2] - c[0] for c in cis]])
    axes[2].errorbar(hospitals, means, yerr=errors, fmt="o", capsize=6, color="steelblue")
    axes[2].axhline(BENCHMARK_SCORE, color="red", ls="--", label=f"Benchmark = {BENCHMARK_SCORE}")
    axes[2].set_title(f"Mean with {CONFIDENCE:.0%} CI")
    axes[2].legend()

    fig.tight_layout()
    fig.savefig("patient_satisfaction_plots.png", dpi=150, bbox_inches="tight")


def main():
    population = load_survey(CSV_PATH)
    sample = stratified_sample(population, SAMPLE_PER_HOSPITAL)
    report = build_report(population, sample)
    print(report)
    with open("patient_satisfaction_report.txt", "w") as file:
        file.write(report)
    plot_results(sample)
    plt.show()


if __name__ == "__main__":
    main()
