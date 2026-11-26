#include <iostream>
#include <cmath>
using namespace std;

double x[] = {2, 12, 40, 5, 12, 3};
double y[] = {3, 30, 50, 1, 10, 4};
int n = 6;

double best = INFINITY;      // smallest distance found so far (starts at infinity
                             // so the first pair checked becomes the best)
int bestI = 0, bestJ = 0;     // the two points that give it

// Check points i and j, and remember them if they are closer
void check(int i, int j) {
    double d = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]));
    if (d < best) {
        best = d;
        bestI = i;
        bestJ = j;
    }
}

// Sort the points by x (simple bubble sort, swaps x and y together)
void sortByX() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (x[j] > x[j + 1]) {
                swap(x[j], x[j + 1]);
                swap(y[j], y[j + 1]);
            }
        }
    }
}

// Find the closest pair among points lo to hi
void closest(int lo, int hi) {
    // Small case: 3 or fewer points, check every pair
    if (hi - lo <= 3) {
        for (int i = lo; i < hi; i++)
            for (int j = i + 1; j < hi; j++)
                check(i, j);
        return;
    }

    // Divide: split at the middle
    int mid = (lo + hi) / 2;
    double midX = x[mid];

    // Conquer: solve the left half and the right half
    closest(lo, mid);
    closest(mid, hi);

    // Combine: check pairs near the middle line (the strip)
    for (int i = lo; i < hi; i++) {
        if (fabs(x[i] - midX) >= best) continue;      // too far from the line
        for (int j = i + 1; j < hi; j++) {
            if (fabs(x[j] - midX) >= best) continue;
            if (fabs(y[i] - y[j]) >= best) continue;  // too far up or down
            check(i, j);
        }
    }
}

int main() {
    sortByX();
    closest(0, n);

    cout << "Closest pair: (" << x[bestI] << ", " << y[bestI] << ") and ("
         << x[bestJ] << ", " << y[bestJ] << ")" << endl;
    cout << "Distance: " << best << endl;
    return 0;
}
