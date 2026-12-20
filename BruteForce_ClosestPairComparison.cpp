#include <iostream>
#include <cstdlib>
#include <cmath>
#include <chrono>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

const int maxPoints = 10000;

double x[maxPoints];
double y[maxPoints];
int n = 0;

double best = INFINITY;
int bestI = 0;
int bestJ = 0;


void generatePoints(int count, int maxCoord) {
    for (int i = 0; i < count; i++) {
        x[i] = rand() % (maxCoord + 1);
        y[i] = rand() % (maxCoord + 1);
    }
}

void check(int i, int j) {
    double dx = x[i] - x[j];
    double dy = y[i] - y[j];
    double distance = sqrt(dx * dx + dy * dy);

    if (distance < best) {
        best = distance;
        bestI = i;
        bestJ = j;
    }
}

void bruteForce() {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            check(i, j);
        }
    }
}

void merge(int left, int mid, int right) {
    static double tempX[maxPoints];
    static double tempY[maxPoints];

    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right) {
        if (x[i] <= x[j]) {
            tempX[k] = x[i];
            tempY[k] = y[i];
            i++;
        } else {
            tempX[k] = x[j];
            tempY[k] = y[j];
            j++;
        }
        k++;
    }

    while (i < mid) {
        tempX[k] = x[i];
        tempY[k] = y[i];
        i++;
        k++;
    }

    while (j < right) {
        tempX[k] = x[j];
        tempY[k] = y[j];
        j++;
        k++;
    }

    for (int a = left; a < right; a++) {
        x[a] = tempX[a];
        y[a] = tempY[a];
    }
}

void sortByX(int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;

    sortByX(left, mid);
    sortByX(mid, right);
    merge(left, mid, right);
}

void closest(int lo, int hi, const vector<int>& py) {
    if (hi - lo <= 3) {
        for (int i = lo; i < hi; i++) {
            for (int j = i + 1; j < hi; j++) {
                check(i, j);
            }
        }
        return;
    }

    int mid = (lo + hi) / 2;
    double midX = x[mid];

    vector<int> leftY;
    vector<int> rightY;

    for (int p : py) {
        if (p < mid) {
            leftY.push_back(p);
        } else {
            rightY.push_back(p);
        }
    }

    closest(lo, mid, leftY);
    closest(mid, hi, rightY);

    vector<int> strip;

    for (int p : py) {
        if (fabs(x[p] - midX) < best) {
            strip.push_back(p);
        }
    }

    int stripSize = static_cast<int>(strip.size());

    for (int i = 0; i < stripSize; i++) {
        for (int j = i + 1;
             j < stripSize && j <= i + 7;
             j++) {

            if (y[strip[j]] - y[strip[i]] >= best) {
                break;
            }

            check(strip[i], strip[j]);
        }
    }
}
void divideAndConquer() {
    sortByX(0, n);

    vector<int> py(n);

    for (int i = 0; i < n; i++) {
        py[i] = i;
    }

    sort(py.begin(), py.end(), [](int a, int b) {
        return y[a] < y[b];
    });

    closest(0, n, py);
}

int main() {
    using Clock = chrono::steady_clock;

    const int trials = 21;
    const int maxCoord = 10000;

    srand(42);

    cout << fixed << setprecision(5);
    cout << "Average of " << trials << " runs per size\n\n";

    cout << left
         << setw(12) << "Points"
         << setw(25) << "Divide and conquer (ms)"
         << setw(20) << "Brute force (ms)"
         << "Speedup\n";

    for (int size : {500, 10000}) {
        n = size;

        double totalDivide = 0.0;
        double totalBrute = 0.0;

        for (int trial = 0; trial < trials; trial++) {
            generatePoints(n, maxCoord);

            vector<double> originalX(x, x + n);
            vector<double> originalY(y, y + n);

            double divideDistance = 0.0;
            double bruteDistance = 0.0;

            auto runAlgorithm = [&](bool useDivide) {
                copy(originalX.begin(), originalX.end(), x);
                copy(originalY.begin(), originalY.end(), y);

                best = INFINITY;
                bestI = 0;
                bestJ = 0;

                auto start = Clock::now();

                if (useDivide) {
                    divideAndConquer();
                } else {
                    bruteForce();
                }

                auto end = Clock::now();

                double elapsed =
                    chrono::duration<double, milli>(
                        end - start
                    ).count();

                if (useDivide) {
                    totalDivide += elapsed;
                    divideDistance = best;
                } else {
                    totalBrute += elapsed;
                    bruteDistance = best;
                }
            };

            if (trial % 2 == 0) {
                runAlgorithm(true);
                runAlgorithm(false);
            } else {
                runAlgorithm(false);
                runAlgorithm(true);
            }
            double tolerance =
                1e-9 * max(1.0,
                           max(divideDistance, bruteDistance));

            if (fabs(divideDistance - bruteDistance)
                > tolerance) {

                cerr << "\nDistance mismatch for n = " << n
                     << ", trial " << trial + 1 << '\n';

                cerr << "Divide and conquer: "
                     << divideDistance << '\n';

                cerr << "Brute force: "
                     << bruteDistance << '\n';

                return 1;
            }
        }

        double averageDivide = totalDivide / trials;
        double averageBrute = totalBrute / trials;

        cout << left
             << setw(12) << n
             << setw(25) << averageDivide
             << setw(20) << averageBrute;

        if (averageDivide > 0.0) {
            cout << averageBrute / averageDivide << "x\n";
        } else {
            cout << "N/A\n";
        }
    }

    cout << "\nMinimum distances matched on all "
         << trials * 2 << " random trials.\n";

    return 0;
}
