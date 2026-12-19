#include <array>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>


bool IsNeighboorPossible(
    const size_t MaxN,
    const size_t MaxM,
    const std::array<int64_t, 2>& Candidate)
{
    if (Candidate[0] > MaxN || Candidate[1] > MaxM || Candidate[0] < 0 || Candidate[1] < 0)
    {
       return false;
    }

    return true;
}

void TestStirng(std::string& TestString, std::unordered_map<std::string, std::pair<size_t, bool>>& WordsMap)
{

    if (TestString.size() == 2)
    {
        auto Itr = WordsMap.find(TestString);
        if (Itr != WordsMap.end())
        {
            Itr->second.second = true;
        }

        auto ItrInverse = WordsMap.find({TestString[1], TestString[0]});
        if (ItrInverse != WordsMap.end())
        {
            ItrInverse->second.second = true;
        }
    }

    else
    {





    }



}


// !!! За да се ползва тази функция трябва да е гарантирано че съседа е валиден, иначе лошо
char GetNeighboorData(const size_t IndexN, const size_t IndexM, const std::vector<std::vector<char>>& Table)
{
    return Table[IndexN][IndexM];
}

bool IsCellEmpty(const char Char)
{
    return Char == ' ';
}




void AddCandidates(
    const int64_t MaxN,
    const int64_t MaxM,
    const int64_t IndexN,
    const int64_t IndexM,
    std::queue<std::array<int64_t, 2>>& Candidates,
    std::vector<std::vector<bool>>& Visited)
{
    const std::array<int64_t, 2> C0 = {IndexN - 1, IndexM - 1};
    const std::array<int64_t, 2> C1 = {IndexN - 1, IndexM};
    const std::array<int64_t, 2> C2 = {IndexN - 1, IndexM + 1};
    const std::array<int64_t, 2> C3 = {IndexN,     IndexM - 1};
    const std::array<int64_t, 2> C4 = {IndexN,     IndexM + 1};
    const std::array<int64_t, 2> C5 = {IndexN + 1, IndexM - 1};
    const std::array<int64_t, 2> C6 = {IndexN + 1, IndexM};
    const std::array<int64_t, 2> C7 = {IndexN + 1, IndexM + 1};

    if (IsNeighboorPossible(MaxN, MaxM, C0) && Visited[C0[0]][C0[1] == false])
    {
       Candidates.push(C0);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C1) && Visited[C1[0]][C1[1] == false])
    {
        Candidates.push(C1);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C2) && Visited[C2[0]][C2[1] == false])
    {
        Candidates.push(C2);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C3) && Visited[C3[0]][C3[1] == false])
    {
        Candidates.push(C3);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C4) && Visited[C4[0]][C4[1] == false])
    {
        Candidates.push(C4);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C5) && Visited[C5[0]][C5[1] == false])
    {
        Candidates.push(C5);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C6) && Visited[C6[0]][C6[1] == false])
    {
        Candidates.push(C6);
    }

    if (IsNeighboorPossible(MaxN, MaxM, C7) && Visited[C7[0]][C7[1] == false])
    {
        Candidates.push(C7);
    }
}

bool ProcessTable(const std::vector<std::vector<char>>& Table, std::vector<std::string>& Words)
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

    std::unordered_map<std::string, std::pair<size_t, bool>> WordsMap;
    WordsMap.reserve(Words.size());

    // правя ънордер мап пазя думата фалсе и ако я нмаеря правя тру пазя и
    // индекса накрая ще обходя картата и ще запиша само тези които ги има ще сортирам по индекс и ще изтрия от вектора със свап по последнияте лементи
    for (size_t Index = 0; Index < Words.size(); ++Index)
    {
        std::pair<std::string, std::pair<size_t, bool>> Word(Words[Index], {Index, false});
        WordsMap.insert(Word);
    }

    const int64_t MaxN = (int64_t)Table.size() - 1;
    const int64_t MaxM = (int64_t)Table[0].size() - 1;


    std::vector<std::vector<bool>> Visited;
    Visited.resize(Table.size());

    for (size_t IndexN = 0; IndexN < Table.size(); ++IndexN)
    {
        Visited.emplace_back(std::vector<bool>(Table[0].size(), false));
    }

    std::string TestString;

    std::queue<std::array<int64_t, 2>> Candidates;

    AddCandidates(MaxN, MaxM, 0, 0, Candidates, Visited);

    if (Table[0][0] != ' ')
    {
        TestString.push_back(Table[0][0]);
    }

    while (Candidates.empty())
    {

        const std::array<int64_t, 2>& CurrentCell = Candidates.front();

        const char Cell = Visited[CurrentCell[0]][CurrentCell[1]] = true;

        if (Cell != ' ')
        {
            TestString.push_back(Cell);
            if (TestString.size() >= 2)
            {
                // тествам отпред назад и отзад напред
            }
        }

        else
        {
            TestString.clear();
        }







    }



    return true;
}


int main()
{
    size_t N = 10;
    size_t M = 10;


    std::vector<std::vector<char>> Table;
    Table.reserve(N);
    for (size_t IndexN = 0; IndexN < N; ++IndexN)
    {
        Table.emplace_back(std::vector<char>(M, ' '));
    }

    std::vector<std::string> Words;
    Words.emplace_back("He");
    Words.emplace_back("is");
    Words.emplace_back("Death");
    Words.emplace_back("Jim");

    ProcessTable(Table, Words);


    return 0;
}
