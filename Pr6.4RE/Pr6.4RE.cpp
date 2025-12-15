#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>

using namespace std;

void Create(double*& a, int n);
void Print(double* a, int n);
int FindMaxAbsIndex(double* a, int n);
double SumBetweenPositives(double* a, int n);
void MoveZerosToEnd(double* a, int n);
void CreateRec(double* a, int n, int i);
void PrintRec(double* a, int n, int i);
int FindMaxAbsIndexRec(double* a, int n, int i, int bestIdx);
void FindTwoPosRec(double* a, int n, int i, int& firstPos, int& secondPos);
double SumBetweenRec(double* a, int i, int secondPos);
void CopyNonZeroRec(double* a, int n, int i, double* tmp, int& k);
void CopyZeroRec(double* a, int n, int i, double* tmp, int& k);
void CopyBackRec(double* a, double* tmp, int n, int i);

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

    Create(a, n);

    cout << "Original array:" << endl;
    Print(a, n);

    int maxAbsIdx = FindMaxAbsIndex(a, n);
    cout << "Max |a[i]| element: index = " << maxAbsIdx
        << ", value = " << fixed << setprecision(2) << a[maxAbsIdx]
        << ", |value| = " << fabs(a[maxAbsIdx]) << endl;

    double sum = SumBetweenPositives(a, n);
    cout << "Sum between 1st and 2nd positives: " << fixed << setprecision(2) << sum << endl;

    MoveZerosToEnd(a, n);

    cout << "Modified array (zeros at the end):" << endl;
    Print(a, n);

    delete[] a;
    return 0;
}

void Create(double*& a, int n) {
    a = new double[n];
    CreateRec(a, n, 0);
}

void CreateRec(double* a, int n, int i) {
    if (i >= n) return;

    a[i] = -5.0 + (rand() % 1000) / 100.0;

    if (rand() % 10 == 0) a[i] = 0.0;

    CreateRec(a, n, i + 1);
}

void Print(double* a, int n) {
    cout << fixed << setprecision(2);
    PrintRec(a, n, 0);
    cout << endl << endl;
}

void PrintRec(double* a, int n, int i) {
    if (i >= n) return;
    cout << setw(8) << a[i];
    PrintRec(a, n, i + 1);
}

int FindMaxAbsIndex(double* a, int n) {
    if (n <= 0) return -1;
    return FindMaxAbsIndexRec(a, n, 1, 0); 
}

int FindMaxAbsIndexRec(double* a, int n, int i, int bestIdx) {
    if (i >= n) return bestIdx;

    if (fabs(a[i]) > fabs(a[bestIdx])) bestIdx = i;
    return FindMaxAbsIndexRec(a, n, i + 1, bestIdx);
}

double SumBetweenPositives(double* a, int n) {
    int firstPos = -1, secondPos = -1;
    FindTwoPosRec(a, n, 0, firstPos, secondPos);

    if (firstPos == -1 || secondPos == -1 || secondPos == firstPos + 1)
        return 0.0;

    return SumBetweenRec(a, firstPos + 1, secondPos);
}

void FindTwoPosRec(double* a, int n, int i, int& firstPos, int& secondPos) {
    if (i >= n) return;
    if (secondPos != -1) return;

    if (a[i] > 0) {
        if (firstPos == -1) firstPos = i;
        else { secondPos = i; return; }
    }

    FindTwoPosRec(a, n, i + 1, firstPos, secondPos);
}

double SumBetweenRec(double* a, int i, int secondPos) {
    if (i >= secondPos) return 0.0;
    return a[i] + SumBetweenRec(a, i + 1, secondPos);
}

void MoveZerosToEnd(double* a, int n) {
    double* tmp = new double[n];
    int k = 0;

    CopyNonZeroRec(a, n, 0, tmp, k);
    CopyZeroRec(a, n, 0, tmp, k);
    CopyBackRec(a, tmp, n, 0);

    delete[] tmp;
}

void CopyNonZeroRec(double* a, int n, int i, double* tmp, int& k) {
    if (i >= n) return;
    if (a[i] != 0.0) tmp[k++] = a[i];
    CopyNonZeroRec(a, n, i + 1, tmp, k);
}

void CopyZeroRec(double* a, int n, int i, double* tmp, int& k) {
    if (i >= n) return;
    if (a[i] == 0.0) tmp[k++] = a[i];
    CopyZeroRec(a, n, i + 1, tmp, k);
}

void CopyBackRec(double* a, double* tmp, int n, int i) {
    if (i >= n) return;
    a[i] = tmp[i];
    CopyBackRec(a, tmp, n, i + 1);
}