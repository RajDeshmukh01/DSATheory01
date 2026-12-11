def factorial(n):
    if n < 0:
        raise ValueError("Factorial not defined for negative numbers")
    result = 1
    for i in range(2, n + 1):
        result *= i
    return result


def permutation(n, r):
    """nPr = n! / (n-r)!  -> number of ways to ARRANGE r items out of n (order matters)"""
    if r > n or r < 0:
        raise ValueError("r must be between 0 and n")
    return factorial(n) // factorial(n - r)


def combination(n, r):
    """nCr = n! / (r! * (n-r)!)  -> number of ways to CHOOSE r items out of n (order doesn't matter)"""
    if r > n or r < 0:
        raise ValueError("r must be between 0 and n")
    return factorial(n) // (factorial(r) * factorial(n - r))


# --- demo ---
n, r = 5, 2
print(f"{n}! = {factorial(n)}")
print(f"{n}P{r} = {permutation(n, r)}")   # arrangements: order matters -> 20
print(f"{n}C{r} = {combination(n, r)}")   # selections: order doesn't matter -> 10