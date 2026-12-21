#include <iostream>
#include "gtest/gtest.h"
#define main Task2Main
#include "../../Task02.cpp"
#undef main


TEST(Task02, TestIsCharEmpty)
{
    char Char = ' ';
    char Char1 = 'a';

    EXPECT_TRUE(IsCellEmpty(Char));
    EXPECT_FALSE(IsCellEmpty(Char1));
}

// TEST(Task02, TestIsNeighboorPossible)
// {
//     const size_t N = 10;
//     const size_t M = 10;
//
//     const size_t MaxN = N - 1;
//     const size_t MaxM = M - 1;
//
//     KNeighbor C0 = {0, 0};
//     KNeighbor C1 = {5, 5};
//     KNeighbor C2 = {-1, 0};
//     KNeighbor C3 = {0, -1};
//     KNeighbor C4 = {10, 1};
//     KNeighbor C5 = {1, 10};
//
//     EXPECT_TRUE(IsNeighborPossible(C0, MaxN, MaxM));
//     EXPECT_TRUE(IsNeighborPossible(C1, MaxN, MaxM));
//
//     EXPECT_FALSE(IsNeighborPossible(C2, MaxN, MaxM));
//     EXPECT_FALSE(IsNeighborPossible(C3, MaxN, MaxM));
//     EXPECT_FALSE(IsNeighborPossible(C4, MaxN, MaxM));
//     EXPECT_FALSE(IsNeighborPossible(C5, MaxN, MaxM));
//
//     size_t N1= 11;
//     size_t M1 = 5;
//
//     size_t MaxN1 = N1 - 1;
//     size_t MaxM1 = M1 - 1;
//
//     KNeighbor C6 = {0, 0};
//     KNeighbor C7 = {5, 4};
//     KNeighbor C8 = {-1, 0};
//     KNeighbor C9 = {0, -1};
//     KNeighbor C10 = {11, 0};
//     KNeighbor C11 = {0, 5};
//
//     EXPECT_TRUE(IsNeighborPossible(C6, MaxN1, MaxM1));
//     EXPECT_TRUE(IsNeighborPossible(C7,MaxN1, MaxM1));
//
//     EXPECT_FALSE(IsNeighborPossible(C8, MaxN1, MaxM1));
//     EXPECT_FALSE(IsNeighborPossible(C9, MaxN1, MaxM1));
//     EXPECT_FALSE(IsNeighborPossible(C10, MaxN1, MaxM));
//     EXPECT_FALSE(IsNeighborPossible(C11, MaxN1, MaxM1));
// }

