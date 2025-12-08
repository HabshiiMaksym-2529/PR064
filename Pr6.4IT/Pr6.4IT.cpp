#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

void Input(double* a, int n);
void Print(const double* a, int n);
double MaxAbsElement(const double* a, int n);
bool Sum(const double* a, int n, double& sum);
void ZerosToEnd(double* a, int n);

int main() {
    int n;
    cout << "n = ";  cin >> n;

    if (n <= 0) {
        cout << "Incorrect n" << endl;
        return 0;
    }

    double* a = new double[n];

    cout << "Input elements:" << endl;
    Input(a, n);

    cout << "Initial array:" << endl;
    Print(a, n);

    double maxAbs = MaxAbsElement(a, n);
    double sum = 0.0;
    bool hasTwoPositives = Sum(a, n, sum);

    ZerosToEnd(a, n);

    cout << endl << "Results:" << endl;
    cout << "Max |a[i]| = " << fixed << setprecision(2) << maxAbs << endl;
    if (hasTwoPositives)
        cout << "Sum between first and second positive elements = "
        << fixed << setprecision(2) << sum << endl;
    else
        cout << "There are less than two positive elements in the array." << endl;

    cout << "Modified array:" << endl;
    Print(a, n);

    delete[] a;
    return 0;
}

void Input(double* a, int n) {
    for (int i = 0; i < n; ++i) {
        cout << "a[" << i << "] = ";
        cin >> a[i];
    }
}

void Print(const double* a, int n) {
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; ++i)
        cout << setw(10) << a[i];
    cout << endl;
}

double MaxAbsElement(const double* a, int n) {
    double maxAbs = fabs(a[0]);
    for (int i = 1; i < n; ++i) {
        double val = fabs(a[i]);
        if (val > maxAbs)
            maxAbs = val;
    }
    return maxAbs;
}

bool Sum(const double* a, int n, double& sum) {
    int first = -1, second = -1;
    for (int i = 0; i < n; ++i) {
        if (a[i] > 0) {
            if (first == -1)
                first = i;
            else {
                second = i;
                break;
            }
        }
    }

    if (first == -1 || second == -1) {
        sum = 0.0;
        return false;
    }

    sum = 0.0;
    for (int i = first + 1; i < second; ++i)
        sum += a[i];

    return true;
}

void ZerosToEnd(double* a, int n) {
    double* tmp = new double[n];
    int k = 0;

    for (int i = 0; i < n; ++i)
        if (a[i] != 0.0)
            tmp[k++] = a[i];

    for (int i = 0; i < n; ++i)
        if (a[i] == 0.0)
            tmp[k++] = a[i];

    for (int i = 0; i < n; ++i)
        a[i] = tmp[i];

    delete[] tmp;
}