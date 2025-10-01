#include "minmax.h"
#include "data.h"
#include <windows.h>
#include <iostream>
#include <vector>

DWORD WINAPI MinMaxThread(LPVOID param) {
    Data* data = (Data*)param;
    std::vector<int>& arr = *(data->arr);

    int minVal = arr[0];
    int maxVal = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
        Sleep(7);
    }

    data->minVal = minVal;
    data->maxVal = maxVal;

    std::cout << "Min: " << minVal << " Max: " << maxVal << std::endl;
    return 0;
};