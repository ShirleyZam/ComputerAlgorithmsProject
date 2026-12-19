#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

const int maxPoints = 1000; // largest number of points the arrays can hold
double x[maxPoints]; //array of x values
double y[maxPoints]; // array of y values
int n = 0; //total amount of points

double best = INFINITY;      // smallest distance found so far (starts at infinity
                             // so the first pair checked becomes the best)
int bestI = 0, bestJ = 0;     // the two points that give it

//Random point generator --> fills x and y with n random points
// each coordinate is a whole number from 0 to maxCoord
void generatePoints(int count, int maxCoord){
    for (int i = 0; i < count; i++){
        x[i] = rand() % (maxCoord + 1); // random x between 0 and maxCoord
        y[i] = rand() % (maxCoord + 1);
    }
}


// check points i and j and remember them if they are closer
void check(int i, int j) {
    double d = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j])); //distance formula
    if (d < best) { // if a pair is closer than the best so far it becomes the new best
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

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <chrono>
using namespace std;

const int maxPoints = 1000; // largest number of points the arrays can hold
double x[maxPoints]; //array of x values
double y[maxPoints]; // array of y values
int n = 0; //total amount of points

double best = INFINITY;      // smallest distance found so far (starts at infinity
                             // so the first pair checked becomes the best)
int bestI = 0, bestJ = 0;     // the two points that give it

//Random point generator --> fills x and y with n random points
// each coordinate is a whole number from 0 to maxCoord
void generatePoints(int count, int maxCoord){
    for (int i = 0; i < count; i++){
        x[i] = rand() % (maxCoord + 1); // random x between 0 and maxCoord
        y[i] = rand() % (maxCoord + 1);
    }
}


// check points i and j and remember them if they are closer
void check(int i, int j) {
    double d = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j])); //distance formula
    if (d < best) { // if a pair is closer than the best so far it becomes the new best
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

    srand(time(0));

    int maxCoord;

    cout << "How many points (2 to " << maxPoints << ")? ";
    cin >> n;

    if (n < 2 || n > maxPoints) {
        cout << "Number of points must be between 2 and " << maxPoints << endl;
        return 1;
    }

    cout << "Largest coordinate value (e.g. 100)? ";
    cin >> maxCoord;

    if (maxCoord < 1) {
        cout << "Largest coordinate must be at least 1" << endl;
        return 1;
    }

    generatePoints(n, maxCoord);

    cout << "Generated points:" << endl;

    for (int i = 0; i < n; i++)
        cout << "(" << x[i] << ", " << y[i] << ")" << endl;

    auto start = chrono::high_resolution_clock::now();

    sortByX();
    closest(0, n);

    auto end = chrono::high_resolution_clock::now();

    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Closest pair: (" << x[bestI] << ", " << y[bestI] << ") and ("
         << x[bestJ] << ", " << y[bestJ] << ")" << endl;

    cout << "Distance: " << best << endl;
    cout << "Execution time: " << elapsed << " milliseconds" << endl;

    return 0;
}
