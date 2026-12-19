#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

struct Point {
    int x;
    int y;
};

struct Result {
    Point first{};
    Point second{};
    double distance = std::numeric_limits<double>::infinity();
};

void checkPair(Point first, Point second, Result& best) {
    const double dx = static_cast<double>(first.x) - second.x;
    const double dy = static_cast<double>(first.y) - second.y;
    const double distance = std::sqrt(dx * dx + dy * dy);
    if (distance < best.distance) {
        best = {first, second, distance};
    }
}

Result bruteForce(const std::vector<Point>& points) {
    Result best;
    for (std::size_t i = 0; i < points.size(); ++i) {
        for (std::size_t j = i + 1; j < points.size(); ++j) {
            checkPair(points[i], points[j], best);
        }
    }
    return best;
}

void closest(const std::vector<Point>& points, std::size_t lo,
             std::size_t hi, Result& best) {
    if (hi - lo <= 3) {
        for (std::size_t i = lo; i < hi; ++i) {
            for (std::size_t j = i + 1; j < hi; ++j) {
                checkPair(points[i], points[j], best);
            }
        }
        return;
    }

    const std::size_t mid = lo + (hi - lo) / 2;
    const double midX = points[mid].x;
    closest(points, lo, mid, best);
    closest(points, mid, hi, best);

    for (std::size_t i = lo; i < hi; ++i) {
        if (std::abs(points[i].x - midX) >= best.distance) {
            continue;
        }
        for (std::size_t j = i + 1; j < hi; ++j) {
            if (std::abs(points[j].x - midX) >= best.distance ||
                std::abs(static_cast<double>(points[i].y) - points[j].y) >=
                    best.distance) {
                continue;
            }
            checkPair(points[i], points[j], best);
        }
    }
}

Result divideAndConquer(std::vector<Point>& points) {
    for (std::size_t pass = 0; pass < points.size(); ++pass) {
        for (std::size_t j = 0; j + 1 < points.size() - pass; ++j) {
            if (points[j].x > points[j + 1].x) {
                std::swap(points[j], points[j + 1]);
            }
        }
    }

    Result best;
    closest(points, 0, points.size(), best);
    return best;
}

bool runCase(const char* name, const std::vector<Point>& points, double expected) {
    auto working = points;
    const Result divide = divideAndConquer(working);
    const Result brute = bruteForce(points);
    const bool passed = divide.distance == expected && brute.distance == expected;
    std::cout << name << ": expected " << expected << ", divide-and-conquer "
              << divide.distance << ", brute force " << brute.distance
              << " (" << (passed ? "PASS" : "FAIL") << ")\n";

    if (passed && name == std::string("Cross-strip")) {
        std::cout << "Cross-strip closest pair: (" << divide.first.x << ", "
                  << divide.first.y << ") and (" << divide.second.x << ", "
                  << divide.second.y << ")\n";
    }
    return passed;
}

int main() {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;

    bool passed = runCase("Cross-strip", {{10, 0}, {0, 0}, {4, 0}, {5, 0}}, 1);
    passed &= runCase("Two points", {{0, 0}, {3, 4}}, 5);
    passed &= runCase("Duplicate points", {{6, 3}, {1, 1}, {6, 3}, {9, 9}}, 0);
    passed &= runCase("Tied minimum", {{0, 0}, {0, 2}, {2, 0}, {2, 2}}, 2);
    if (!passed) {
        return 1;
    }

    constexpr int trials = 21;
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> coordinate(0, 10000);
    std::cout << "\nMedian of " << trials << " trials per size (ms)\n";
    std::cout << "n\tDivide-and-conquer\tBrute force\n";
    std::cout << std::fixed << std::setprecision(5);

    for (int size : {100, 500, 1000}) {
        std::vector<double> divideTimes;
        std::vector<double> bruteTimes;
        for (int trial = 0; trial < trials; ++trial) {
            std::vector<Point> points(size);
            for (Point& point : points) {
                point = {coordinate(generator), coordinate(generator)};
            }
            auto working = points;
            Result divide;
            Result brute;
            const auto timeDivide = [&] {
                const auto start = Clock::now();
                divide = divideAndConquer(working);
                divideTimes.push_back(Milliseconds(Clock::now() - start).count());
            };
            const auto timeBrute = [&] {
                const auto start = Clock::now();
                brute = bruteForce(points);
                bruteTimes.push_back(Milliseconds(Clock::now() - start).count());
            };

           
            if (trial % 2 == 0) {
                timeDivide();
                timeBrute();
            } else {
                timeBrute();
                timeDivide();
            }
            if (divide.distance != brute.distance) {
                std::cerr << "Distance mismatch for n = " << size
                          << ", trial " << trial + 1 << '\n';
                return 1;
            }
        }
        std::sort(divideTimes.begin(), divideTimes.end());
        std::sort(bruteTimes.begin(), bruteTimes.end());
        std::cout << size << '\t' << divideTimes[trials / 2] << "\t\t\t"
                  << bruteTimes[trials / 2] << '\n';
    }
    std::cout << "Distances matched on all 63 random trials.\n";
}



