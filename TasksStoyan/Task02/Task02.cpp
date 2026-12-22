#include <algorithm>
#include <array>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>


bool IsNeighborPosible(
    const int64_t NeighborN,
    const int64_t NeighborM,
    const int64_t MaxN,
    const int64_t MaxM,
    const std::vector<std::vector<char>>& Table,
    std::vector<std::array<int64_t, 2>>& VisitedCells)
{

    if (NeighborN > MaxN || NeighborM > MaxM || NeighborN < 0 || NeighborM < 0)
    {
        return false;
    }

    const std::array<int64_t, 2> Neighbor{NeighborN, NeighborM};

    if (std::ranges::find(VisitedCells, Neighbor) != VisitedCells.end())
    {
        return false;
    }

    if (Table[NeighborN][NeighborM] == ' ')
    {
        return false;
    }

    return true;
}


std::string ProcessNeighbor(
    const int64_t CurrentrN,
    const int64_t CurrentM,
    const int64_t MaxN,
    const int64_t MaxM,
    const std::vector<std::vector<char>>& Table,
    std::vector<std::array<int64_t, 2>>& Visited,
    std::string& TestString,
    std::unordered_map<std::string,
    std::pair<int64_t, bool>>& WordsMap)
{
    Visited.push_back({CurrentrN, CurrentM});

    TestString.push_back(Table[CurrentrN][CurrentM]);

    printf("%s\n", TestString.c_str());

    if (WordsMap.find(TestString) != WordsMap.end())
    {
        WordsMap[TestString].second = true;
    }

    bool bUp = IsNeighborPosible(CurrentrN + 1, CurrentM, MaxN, MaxM, Table, Visited);
    bool bDown = IsNeighborPosible(CurrentrN - 1, CurrentM, MaxN, MaxM, Table, Visited);
    bool bLeft = IsNeighborPosible(CurrentrN, CurrentM - 1 , MaxN, MaxM, Table, Visited);
    bool bRight = IsNeighborPosible(CurrentrN, CurrentM + 1 , MaxN, MaxM, Table, Visited);

    if (bUp)
    {
        ProcessNeighbor(CurrentrN + 1, CurrentM, MaxN, MaxM, Table, Visited, TestString, WordsMap);
    }

    if (bDown)
    {
        ProcessNeighbor(CurrentrN - 1, CurrentM, MaxN, MaxM, Table, Visited, TestString, WordsMap);
    }

    if (bLeft)
    {
        ProcessNeighbor(CurrentrN, CurrentM - 1, MaxN, MaxM, Table, Visited, TestString, WordsMap);
    }

    if (bRight)
    {
        ProcessNeighbor(CurrentrN, CurrentM + 1, MaxN, MaxM, Table, Visited, TestString, WordsMap);
    }

    TestString.pop_back();

    return TestString;
}


void TryToFindString(std::string& TestString, std::unordered_map<std::string, std::pair<size_t, bool>>& WordsMap)
{
    const auto Itr = WordsMap.find(TestString);

    if ( Itr != WordsMap.end())
    {
       Itr->second.second = true;
    }
}


bool ValidateTableAndWords(const std::vector<std::vector<char>>& Table, std::vector<std::string>& Words)
{
    if (Table.empty())
    {
        std::printf("Warning Incorrect Input - Table is empty.\n");
        return false;
    }

    if (Words.empty())
    {
        std::printf("Warning Incorrect Input - Words is empty.\n");
        return false;
    }

    return true;
}

void InitWordMap(std::unordered_map<std::string, std::pair<int64_t, bool>>& WordsMap, std::vector<std::string>& Words)
{
    WordsMap.reserve(Words.size());

    for (size_t Index = 0; Index < Words.size(); ++Index)
    {
        std::pair<std::string, std::pair<size_t, bool>> Word(Words[Index], {Index, false});
        WordsMap.insert(Word);
    }
}


bool ProcessCell(
        int64_t CellN,
        int64_t CellM,
        int64_t MaxN,
        int64_t MaxM,
        const std::vector<std::vector<char>>& Table,
        std::unordered_map<std::string, std::pair<int64_t, bool>>& WordsMap)
{
    if (Table[CellN][CellM] == ' ')
    {
        return false;
    }

    std::string TestString;
    TestString.reserve(128);

    std::vector<std::array<int64_t, 2>> Visited;
    Visited.reserve(MaxN * MaxM);

    ProcessNeighbor(CellN, CellM, MaxN, MaxM, Table, Visited, TestString, WordsMap);

    return true;
}

bool ProcessTable(
    const int64_t MaxN,
    const int64_t MaxM,
    const std::vector<std::vector<char>>& Table,
    std::vector<std::string>& Words)
{
    if (!ValidateTableAndWords(Table, Words))
    {
        return false;
    }

    // правя ънордер мап пазя думата фалсе и ако я нмаеря правя тру пазя и
    // индекса накрая ще обходя картата и ще запиша само тези които ги има ще сортирам по индекс и ще изтрия от вектора със свап по последнияте лементи
    std::unordered_map<std::string, std::pair<int64_t, bool>> WordsMap;
    InitWordMap(WordsMap, Words);

    ProcessCell(5, 0, MaxN, MaxM, Table, WordsMap);

    for (const auto& Word : WordsMap)
    {
        printf("%s %c %lld\n", Word.first.c_str(), Word.second.second ? 'T' : 'F', Word.second.first);
    }

    std::vector<int64_t> Indices;
    Indices.reserve(WordsMap.size());

    for (const auto& W : WordsMap)
    {
        if (W.second.second)
        {
            Indices.push_back(W.second.first);
        }
    }

    std::ranges::sort(Indices);

    for (const auto& Index : Indices)
    {
        const uint64_t LastIndex = Words.size()-1;

        std::string& Word = Words[Index];

        if (Indices[Index] == LastIndex)
        {
            printf("%llu", Words.size());
            Words.pop_back();
        }

        else
        {
            printf("%llu", Words.size());
           std::swap(Words[Index], Words.back());
           Words.pop_back();
        }
    }


    for (const auto& Word : Words)
    {
        printf("%s\n", Word.c_str());
    }


    return true;
}


int main()
{
    int64_t N = 10;
    int64_t M = 10;

    std::vector<std::vector<char>> Table;
    Table.reserve(N);
    for (size_t IndexN = 0; IndexN < N; ++IndexN)
    {
        Table.emplace_back(std::vector<char>(M, ' '));
    }

    Table[5][0] = 'H';
    Table[4][0] = 'A';
    Table[3][0] = 'L';
    Table[2][0] = 'A';
    Table[1][0] = 'L';

    Table[5][1] = 'E';
    Table[4][1] = 'I';
    Table[3][1] = 'S';
    Table[2][1] = ' ';
    Table[1][1] = 'U';

    Table[5][2] = ' ';
    Table[4][2] = 'E';
    Table[3][2] = 'D';
    Table[2][2] = 'J';
    Table[1][2] = ' ';

    Table[5][3] = ' ';
    Table[4][3] = 'A';
    Table[3][3] = ' ';
    Table[2][3] = 'I';
    Table[1][3] = ' ';

    Table[5][4] = ' ';
    Table[4][4] = 'T';
    Table[3][4] = 'H';
    Table[2][4] = 'M';
    Table[1][4] = ' ';

    std::vector<std::string> Words;
    Words.emplace_back("HE");
    Words.emplace_back("IS");
    Words.emplace_back("DEATH");
    Words.emplace_back("JIM");
    Words.emplace_back("HALALU");


    ProcessTable(M, N, Table, Words);

    return 0;
}
