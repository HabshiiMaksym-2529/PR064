#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>

using namespace std;

// Прототипи функцій
void Input(double*& a, int n);
void Print(double* a, int n);
int MaxAbsIndex(double* a, int n);          // 1.1
double Sum(double* a, int n);   // 1.2
void ZerosToEnd(double* a, int n);          // 2 (стійко)

int main() {
    srand((unsigned)time(NULL));

    int n;
    cout << "Enter array size n: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid size!" << endl;
        return 1;
    }

    double* a = nullptr;

    Input(a, n);

    cout << "Original array:" << endl;
    Print(a, n);

    int maxAbsIdx = MaxAbsIndex(a, n);
    cout << "Max |a[i]| element: index = " << maxAbsIdx
        << ", value = " << fixed << setprecision(2) << a[maxAbsIdx]
        << ", |value| = " << fabs(a[maxAbsIdx]) << endl;

    double sum = Sum(a, n);
    cout << "Sum between 1st and 2nd positives: " << fixed << setprecision(2) << sum << endl;

    ZerosToEnd(a, n);

    cout << "Modified array (zeros at the end):" << endl;
    Print(a, n);

    delete[] a;
    return 0;
}

void Input(double*& a, int n) {
    a = new double[n];
    for (int i = 0; i < n; i++) {
        a[i] = -5.0 + (rand() % 1000) / 100.0;
        if (rand() % 10 == 0) a[i] = 0.0;
    }
}

void Print(double* a, int n) {
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; i++) {
        cout << setw(8) << a[i];
    }
    cout << endl << endl;
}

int MaxAbsIndex(double* a, int n) {
    if (n == 0) return -1;

    int idx = 0;
    double best = fabs(a[0]);

    for (int i = 1; i < n; i++) {
        double val = fabs(a[i]);
        if (val > best) {
            best = val;
            idx = i;
        }
    }
    return idx;
}

double Sum(double* a, int n) {
    int firstPos = -1, secondPos = -1;

    for (int i = 0; i < n; i++) {
        if (a[i] > 0) { firstPos = i; break; }
    }
    if (firstPos == -1) return 0.0;

    for (int i = firstPos + 1; i < n; i++) {
        if (a[i] > 0) { secondPos = i; break; }
    }
    if (secondPos == -1 || secondPos == firstPos + 1) return 0.0;

    double sum = 0.0;
    for (int i = firstPos + 1; i < secondPos; i++) sum += a[i];
    return sum;
}

void ZerosToEnd(double* a, int n) {
    double* temp = new double[n];
    int k = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] != 0.0) temp[k++] = a[i];
    }

    for (int i = 0; i < n; i++) {
        if (a[i] == 0.0) temp[k++] = a[i];
    }

    for (int i = 0; i < n; i++) a[i] = temp[i];

    delete[] temp;
}