# Sampling without replacement in C++

How much does the chance of drawing a red card change after you draw one? A red first draw leaves 25 red cards among 51. A black first draw leaves 26. That dependence makes extreme outcomes less likely.

This revision of my 2017 undergraduate probability exercise compares **100,000 shuffled samples** with the exact hypergeometric distribution. Each trial takes 10 cards from a balanced deck of 52. The expected red count is five either way, but sampling without replacement reduces the variance from 2.50 to 2.06.

| Red cards | Exact probability | Example simulation | With replacement |
|---:|---:|---:|---:|
| 0 | 0.034% | 0.035% | 0.098% |
| 3 | 10.811% | 10.820% | 11.719% |
| 5 | 27.351% | 27.446% | 24.609% |
| 10 | 0.034% | 0.036% | 0.098% |

If I put each card back, the chance of ten red cards is 1 in 1,024. Keeping the cards out drops it to about 1 in 2,978. The difference matters when estimating rare outcomes from a small population.

### How much should the simulation vary?

In 100,000 trials, expect about 34 all-red samples. The standard deviation of that count is about 5.8 trials. Seeing 36 in the example run is well within one standard deviation. The 10 draws in one sample are dependent, but the experiment reshuffles the full deck between trials. That makes the count of all-red samples across trials binomial with standard deviation √(np(1 − p)), where p is the exact probability of ten reds.

The exact probability for k red cards is C(26, k) × C(26, 10 − k) / C(52, 10). The program prints all eleven outcomes. It checks total probability, symmetry, mean, variance, trial count and repeatability. The fixed seed reproduces a run within the same standard library. Different implementations of std::shuffle can give slightly different simulated values.

## Run

Open the included solution in Visual Studio 2022 with the C++ workload, or build with a C++17 compiler.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic deck_of_cards.cpp -o sample
./sample
```

No external libraries or data files are required.

[More applied statistics and data projects](https://github.com/Justin-Daniels-G/Justin-Daniels-G#readme)
