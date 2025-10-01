#include <gtest/gtest.h>
#include <vector>
#include "data.h"
#include "minmax.h"
#include "average.h"


static void run_minmax_and_average(Data& data) {

    MinMaxThread(static_cast<LPVOID>(&data));
    AverageThread(static_cast<LPVOID>(&data));
}



TEST(MinMaxThreadTests, PositiveNegativeDuplicates) {
    std::vector<int> arr = { 5, -3, 7, 7, -10, 0, 2, -10 };
    Data d{ &arr, 0, 0, 0.0 };

    MinMaxThread(static_cast<LPVOID>(&d));

    EXPECT_EQ(d.minVal, -10);
    EXPECT_EQ(d.maxVal, 7);
}

TEST(MinMaxThreadTests, SingleElement) {
    std::vector<int> arr = { 42 };
    Data d{ &arr, 0, 0, 0.0 };

    MinMaxThread(static_cast<LPVOID>(&d));

    EXPECT_EQ(d.minVal, 42);
    EXPECT_EQ(d.maxVal, 42);
}

TEST(MinMaxThreadTests, AllEqual) {
    std::vector<int> arr = { 3, 3, 3, 3 };
    Data d{ &arr, 0, 0, 0.0 };

    MinMaxThread(static_cast<LPVOID>(&d));

    EXPECT_EQ(d.minVal, 3);
    EXPECT_EQ(d.maxVal, 3);
}



TEST(AverageThreadTests, AverageMixedValues) {
    std::vector<int> arr = { 5, -3, 7, -10, 1 };
    Data d{ &arr, 0, 0, 0.0 };

    AverageThread(static_cast<LPVOID>(&d));

    
    EXPECT_DOUBLE_EQ(d.average, 0.0);
}

TEST(AverageThreadTests, AverageSingleElement) {
    std::vector<int> arr = { 10 };
    Data d{ &arr, 0, 0, 0.0 };

    AverageThread(static_cast<LPVOID>(&d));

    EXPECT_DOUBLE_EQ(d.average, 10.0);
}

TEST(AverageThreadTests, AverageAllEqualElements) {
    std::vector<int> arr = { 4, 4, 4, 4 };
    Data d{ &arr, 0, 0, 0.0 };

    AverageThread(static_cast<LPVOID>(&d));

    EXPECT_DOUBLE_EQ(d.average, 4.0);
}



TEST(MinMaxAndAverageTests, ReplaceMinMax) {

    std::vector<int> arr = { 5, -3, 7, 7, -10, 0, 2, -10 };
    Data d{ &arr, 0, 0, 0.0 };

    run_minmax_and_average(d);


    for (int& x : arr) {
        if (x == d.minVal || x == d.maxVal) {
            x = static_cast<int>(d.average);
        }
    }

   

    std::vector<int> expected = { 5, -3, 0, 0, 0, 0, 2, 0 };
    EXPECT_EQ(arr, expected);
}

TEST(MinMaxAndAverageTests, MinEqualsMaxEqualsAverage) {
    
    std::vector<int> arr = { 3, 3, 3 };
    Data d{ &arr, 0, 0, 0.0 };

    run_minmax_and_average(d);

    for (int& x : arr) {
        if (x == d.minVal || x == d.maxVal) {
            x = static_cast<int>(d.average);
        }
    }

    std::vector<int> expected = { 3, 3, 3 };
    EXPECT_EQ(arr, expected);
}