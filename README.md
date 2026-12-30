# Sampling without replacement in C++

How much does the chance of drawing a red card change after you draw one? A red first draw leaves 25 red cards among 51. A black first draw leaves 26. That dependence makes extreme outcomes less likely.

This revision of my 2017 undergraduate probability exercise compares **100,000 shuffled samples** with the exact hypergeometric distribution. Each trial takes 10 cards from a balanced deck of 52. The expected red count is five either way, but sampling without replacement reduces the variance from 2.50 to 2.06.

| Red cards | Exact probability | Example simulation |
|---:|---:|---:|
| 0 | 0.034% | 0.035% |
| 3 | 10.811% | 10.820% |
| 5 | 27.352% | 27.446% |
| 10 | 0.034% | 0.036% |

The exact probability for k red cards is C(26, k) × C(26, 10 − k) / C(52, 10). The program prints all eleven outcomes. It checks total probability, symmetry, mean, variance, trial count and repeatability. The fixed seed reproduces a run within the same standard library. Different implementations of std::shuffle can give slightly different simulated values.

## Run

Open the included solution in Visual Studio 2022 with the C++ workload, or build with a C++17 compiler.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic deck_of_cards.cpp -o sample
./sample
```

No external libraries or data files are required.
