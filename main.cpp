#include <iostream>
#include <cmath>
using namespace std;

double x[] = {2, 12, 40, 5, 12, 3}; //array of x values
double y[] = {3, 30, 50, 1, 10, 4}; // array of y values
int n = 6; //total amount of points

double best = INFINITY;      // smallest distance found so far (starts at infinity
                             // so the first pair checked becomes the best)
int bestI = 0, bestJ = 0;     // the two points that give it

// check points i and j and remember them if they are closer
void check(int i, int j) {
    double d = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j])); //distance formula
    if (d < best) { // if a pair is closer than the best so far, it becomes the new best
        best = d;
        bestI = i;
        bestJ = j;
    }
}

// Sort the points Bubble Sort --> Walks through the list --> Sorts by X 
void sortByX() {
    for (int i = 0; i < n; i++) { //outer loop makes one pass through the list 
        for (int j = 0; j < n - 1 - i; j++) { // inner loop walks through neighboring pairs
            if (x[j] > x[j + 1]) {
                swap(x[j], x[j + 1]);
                swap(y[j], y[j + 1]);
            }//swaps y everytime it swaps x so they do not get mixed up 
        }
    }
}

// Find the closest pair among points lo to hi
void closest(int lo, int hi) {
    // Small case:check every pair with 3 or fewer points
    if (hi - lo <= 3) {
        for (int i = lo; i < hi; i++) // picks each point in the puece as the first point
            for (int j = i + 1; j < hi; j++) // picks each point after it as the second point
                check(i, j); //updates best
        return;
    }

    // Divide: split at the middle
    int mid = (lo + hi) / 2; //find the middle position
    double midX = x[mid]; // saves the middle points x value --> vertical dividing line

    // Conquer solve the left half and the right half
    closest(lo, mid);
    closest(mid, hi);

    // Combine checks pairs near the middle line (the strip)
    for (int i = lo; i < hi; i++) { // goes through every point in this piece as the first point 
        if (fabs(x[i] - midX) >= best) continue;      // too far from the line
        for (int j = i + 1; j < hi; j++) { // goes through every point after i as the second point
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
