#include <iostream>
#include "gtest/gtest.h"
#define main Task2Main
#include "Task02.cpp"
#undef main


TEST(Task02, TestIsCharEmpty)
{
    char Char = ' ';
    char Char1 = 'a';

    EXPECT_TRUE(IsCellEmpty(Char));
    EXPECT_FALSE(IsCellEmpty(Char1));
}

TEST(Task02, TestIsNeighboorPossible)
{
    const size_t N = 10;
    const size_t M = 10;

    const size_t MaxN = N - 1;
    const size_t MaxM = M - 1;

    std::vector<std::vector<char>> Table(N, std::vector<char>(M, ' '));

    constexpr std::array<int64_t, 2> C0 = {0, 0};
    constexpr std::array<int64_t, 2> C1 = {5, 5};
    constexpr std::array<int64_t, 2> C2 = {-1, 0};
    constexpr std::array<int64_t, 2> C3 = {0, -1};
    constexpr std::array<int64_t, 2> C4 = {10, 1};
    constexpr std::array<int64_t, 2> C5 = {1, 10};

    EXPECT_TRUE(IsNeighboorPossible(MaxN, MaxM, C0));
    EXPECT_TRUE(IsNeighboorPossible(MaxN, MaxM, C1));

    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, C2));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, C3));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, C4));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, C5));

    size_t N1= 11;
    size_t M1 = 5;

    size_t MaxN1 = N1 - 1;
    size_t MaxM1 = M1 - 1;

    std::vector<std::vector<char>> Table1(N1, std::vector<char>(M1, ' '));

    constexpr std::array<int64_t, 2> C6 = {0, 0};
    constexpr std::array<int64_t, 2> C7 = {5, 4};
    constexpr std::array<int64_t, 2> C8 = {-1, 0};
    constexpr std::array<int64_t, 2> C9 = {0, -1};
    constexpr std::array<int64_t, 2> C10 = {11, 0};
    constexpr std::array<int64_t, 2> C11 = {0, 5};

    EXPECT_TRUE(IsNeighboorPossible(MaxN1, MaxM1, C6));
    EXPECT_TRUE(IsNeighboorPossible(MaxN1, MaxM1, C7));

    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, C8));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, C9));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, C10));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, C11));
}

