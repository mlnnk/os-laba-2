#include <windows.h>
#include <iostream>
#include <vector>
#include "data.h"
#include "average.h"
#include "minmax.h"
using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    Data data;
    data.arr = &arr;


    HANDLE MinMax = CreateThread(NULL, 0, MinMaxThread, &data, 0, NULL);
    HANDLE Average = CreateThread(NULL, 0, AverageThread, &data, 0, NULL);


    WaitForSingleObject(MinMax, INFINITE);
    WaitForSingleObject(Average, INFINITE);


    for (int& x : arr) {
        if (x == data.minVal || x == data.maxVal) {
            x = (int)data.average;
        }
    }

    cout << "Массив после замены: ";
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;


    CloseHandle(MinMax);
    CloseHandle(Average);

    return 0;
}
