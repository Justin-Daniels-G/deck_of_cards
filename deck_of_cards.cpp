// A finite-population sampling experiment. Each integer represents a unique card.
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>

using Deck = std::array<int, 52>;
constexpr int sample_size = 10;
using Counts = std::array<int, sample_size + 1>;

double choose(int n, int k) {
    if (k < 0 || k > n) return 0;
    double result = 1;
    for (int i = 1; i <= k; ++i)
        result = result * (n - i + 1) / i;
    return result;
}

// Cards 0..25 are red. Every subset of 10 cards is equally likely.
double probability(int red) {
    return choose(26, red) * choose(26, sample_size - red) / choose(52, sample_size);
}

Counts simulate(int trials, unsigned seed) {
    std::mt19937 rng(seed);
    Counts counts{};
    Deck deck{};
    std::iota(deck.begin(), deck.end(), 0);
    for (int t = 0; t < trials; ++t) {
        std::shuffle(deck.begin(), deck.end(), rng);
        const auto red = std::count_if(deck.begin(), deck.begin() + sample_size,
                                       [](int card) { return card < 26; });
        ++counts.at(red);
    }
    return counts;
}

void check(bool passed) {
    if (!passed) throw std::logic_error("Sampling check failed");
}

int main() {
    constexpr int trials = 100000;
    const auto counts = simulate(trials, 2017);
    check(std::accumulate(counts.begin(), counts.end(), 0) == trials);
    check(simulate(100, 17) == simulate(100, 17));
    check(choose(52, 10) == 15820024220.0);
    double mass = 0, mean = 0, variance = 0, empirical_mean = 0;
    double empirical_second_moment = 0, replacement_mass = 0;
    std::cout << "Red     Exact     Simulated  With replacement\n" << std::fixed << std::setprecision(6);
    for (int k = 0; k <= sample_size; ++k) {
        const double p = probability(k);
        const double observed = static_cast<double>(counts[k]) / trials;
        // Independent draws from a balanced deck follow Binomial(10, 0.5).
        const double independent = choose(sample_size, k) / std::pow(2.0, sample_size);
        replacement_mass += independent;
        empirical_second_moment += k * k * observed;
        check(std::abs(p - probability(sample_size - k)) < 1e-12);
        mass += p;
        mean += k * p;
        variance += (k - 5) * (k - 5) * p;
        empirical_mean += k * observed;
        std::cout << std::setw(3) << k << "     " << p << "  " << observed
                  << "   " << independent << '\n';
    }
    const double empirical_variance = empirical_second_moment - empirical_mean * empirical_mean;
    check(std::abs(replacement_mass - 1) < 1e-12);
    check(std::abs(mass - 1) < 1e-12 && std::abs(mean - 5) < 1e-12);
    check(std::abs(variance - 2.5 * 42 / 51) < 1e-12);
    // Each trial either draws ten red cards or does not. Count variability
    // across independent trials is binomial even though draws within one are dependent.
    const double p_all_red = probability(sample_size);
    const double expected_hits = trials * p_all_red;
    const double hit_sd = std::sqrt(expected_hits * (1 - p_all_red));
    check(std::abs(p_all_red - probability(0)) < 1e-12);
    std::cout << "All-red trials: " << counts[sample_size]
              << " (expected " << expected_hits << ", standard deviation " << hit_sd << ")\n";
    std::cout << "Mean red count: " << empirical_mean << " (expected 5)\n"
              << "Simulated variance: " << empirical_variance << '\n'
              << "Variance without replacement: " << variance
              << " (with replacement: 2.5)\n";
}
