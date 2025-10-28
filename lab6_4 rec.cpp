#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void InputArray(double* arr, int i, int n) {
    if (i >= n) return;
    cin >> arr[i];
    InputArray(arr, i + 1, n);
}

int FindMaxAbsIndex(double* arr, int n, int i = 0, int maxIndex = 0) {
    if (i >= n) return maxIndex;
    if (fabs(arr[i]) > fabs(arr[maxIndex]))
        maxIndex = i;
    return FindMaxAbsIndex(arr, n, i + 1, maxIndex);
}

int FindFirstPositiveIndex(double* arr, int n, int i = 0) {
    if (i >= n) return -1;
    if (arr[i] > 0) return i;
    return FindFirstPositiveIndex(arr, n, i + 1);
}

double SumAfterFirstPositive(double* arr, int n, int i) {
    if (i >= n) return 0;
    return arr[i] + SumAfterFirstPositive(arr, n, i + 1);
}

int CopyInRange(double* arr, double* temp, int n, double a, double b, int i = 0, int k = 0) {
    if (i >= n) return k;
    int intPart = static_cast<int>(arr[i]);
    if (intPart >= a && intPart <= b)
        temp[k++] = arr[i];
    return CopyInRange(arr, temp, n, a, b, i + 1, k);
}

int CopyOutRange(double* arr, double* temp, int n, double a, double b, int i, int k) {
    if (i >= n) return k;
    int intPart = static_cast<int>(arr[i]);
    if (intPart < a || intPart > b)
        temp[k++] = arr[i];
    return CopyOutRange(arr, temp, n, a, b, i + 1, k);
}

void PrintArray(double* arr, int i, int n) {
    if (i >= n) return;
    cout << fixed << setprecision(2) << arr[i] << " ";
    PrintArray(arr, i + 1, n);
}

int main() {
    setlocale(LC_ALL, "C");

    int n;
    double a, b;

    cout << "Enter array size n: ";
    cin >> n;
    if (n <= 0) {
        cout << "Array size must be positive!" << endl;
        return 1;
    }

    cout << "Enter parameters a and b: ";
    cin >> a >> b;

    double* arr = new double[n];

    cout << "Enter array elements:" << endl;
    InputArray(arr, 0, n);

    int indexMaxAbs = FindMaxAbsIndex(arr, n);
    cout << "Index of maximum absolute element: " << indexMaxAbs << endl;

    int firstPosIndex = FindFirstPositiveIndex(arr, n);
    double sum = 0;
    if (firstPosIndex != -1 && firstPosIndex + 1 < n)
        sum = SumAfterFirstPositive(arr, n, firstPosIndex + 1);
    cout << "Sum of elements after first positive: " << sum << endl;

    double* temp = new double[n];
    int k = CopyInRange(arr, temp, n, a, b, 0, 0);
    CopyOutRange(arr, temp, n, a, b, 0, k);

    cout << "Transformed array: ";
    PrintArray(temp, 0, n);
    cout << endl;

    delete[] temp;
    delete[] arr;
    return 0;
}
