#include "sssp/stats.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

double findMean(const std::vector<double> times) {
    if (times.empty()) {
        return 0.0;
    }
    return std::accumulate(times.begin(), times.end(), 0.0) / times.size();
}

double findMedian(std::vector<double> times) {
    if (times.empty()) {
        return 0.0;
    }

    std::sort(times.begin(), times.end());
    if (times.size() & 1) {
        return times[times.size() / 2];
    }
    return (times[times.size() / 2 - 1] + times[times.size() / 2]) / 2.0;
}

double findStandardDeviation(const std::vector<double> times) {
    if (times.size() <= 1) {
        return 0.0;
    }

    const double mean = findMean(times);
    double variance = 0.0;
    for (double x : times) {
        variance += (x - mean) * (x - mean);
    }
    variance /= (times.size() - 1);
    return std::sqrt(variance);
}
