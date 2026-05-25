# perf_report.h
# Name: Yacoub Dawli
# Course: dt046g
# Lab: Lab 2
# Date: 2025-05-01




import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path
from scipy.optimize import curve_fit


PREFIX = Path('graphing_results')


def lstrip_title(line: str) -> str:
    """first line looks like 'Sorting performance - insert_sort_rand'."""
    return line.rsplit('-', 1)[-1].strip()


def quad(x, a, b, c):
    return a * x ** 2 + b * x + c


def plot_txt(txt_path: Path):
    df = pd.read_csv(txt_path, delim_whitespace=True, skiprows=1).set_index('N')
    n           = df.index.values
    mean, sigma = df['T[ms]'].values, df['Stdev[ms]'].values

    # quadratic curve‑fit
    popt, _ = curve_fit(quad, n, mean)
    xfit = np.linspace(n[0], n[-1], 200)
    yfit = quad(xfit, *popt)

    # pretty label: everything after "_sort_"
    with txt_path.open() as fh:
        raw_title = lstrip_title(fh.readline())
    label = raw_title.split('_sort_')[-1]

    plt.errorbar(n, mean, yerr=sigma, fmt='o', capsize=4, label=label)
    plt.plot(xfit, yfit, linewidth=1.2, label="(approx. fit)")


def main():
    groups = [
        ['insert_sort_const.txt', 'insert_sort_monot_incr.txt', 'insert_sort_rand.txt'],
        ['select_sort_const.txt', 'select_sort_rand.txt', 'select_sort_monot_incr.txt'],
        ['right_pivot_quick_sort_rand.txt', 'right_pivot_quick_sort_const.txt'],
        ['medof3_quick_sort_rand.txt', 'medof3_quick_sort_const.txt'],
        ['std_sort_const.txt', 'std_sort_rand.txt'],
    ]

    for idx, files in enumerate(groups, 1):
        plt.figure(f'Fig{idx}')
        for f in files:
            plot_txt(PREFIX / f)
        plt.title(f'Group {idx}')
        plt.xlabel('N'); plt.ylabel('Mean time [ms]')
        plt.legend()

    plt.show()


if __name__ == '__main__':
    main()
