#include "average.h"
#include <windows.h>
#include "data.h"
#include <iostream>
#include <vector>

DWORD WINAPI AverageThread(LPVOID param) {
    Data* data = (Data*)param;
    std::vector<int>& arr = *(data->arr);

    int sum = 0;
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
        Sleep(12);
    }

    data->average = static_cast<double>(sum) / arr.size();
    std::cout << "Avg: " << data->average << std::endl;
    return 0;
};