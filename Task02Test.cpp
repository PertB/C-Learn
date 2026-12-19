#include <iostream>
#include "gtest/gtest.h"
#define main Task2Main
#include "Task02.cpp"
#undef main


TEST(Task02, TestIsCharEmpty)
{
    char Char = ' ';
    char Char1 = 'a';

    EXPECT_TRUE(IsCharEmpty(Char));
    EXPECT_FALSE(IsCharEmpty(Char1));
}

TEST(Task02, TestIsNeighboorPossible)
{
    size_t N = 10;
    size_t M = 10;

    size_t MaxN = N - 1;
    size_t MaxM = M - 1;

    std::vector<std::vector<char>> Table(N, std::vector<char>(M, ' '));

    EXPECT_TRUE(IsNeighboorPossible(MaxN, MaxM, 0, 0));
    EXPECT_TRUE(IsNeighboorPossible(MaxN, MaxM, 5, 5));

    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, -1, 0));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, 0, -1));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, 10, 1));
    EXPECT_FALSE(IsNeighboorPossible(MaxN, MaxM, 1, 10));

    size_t N1= 11;
    size_t M1 = 5;

    size_t MaxN1 = N1 - 1;
    size_t MaxM1 = M1 - 1;

    std::vector<std::vector<char>> Table1(N1, std::vector<char>(M1, ' '));

    EXPECT_TRUE(IsNeighboorPossible(MaxN1, MaxM1, 0, 0));
    EXPECT_TRUE(IsNeighboorPossible(MaxN1, MaxM1, 5, 4));

    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, -1, 0));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, 0, -1));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, 11, 0));
    EXPECT_FALSE(IsNeighboorPossible(MaxN1, MaxM1, 0, 5));
}

