#include <array>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

struct KPosition
{
    int64_t N = -1;
    int64_t M = -1;

    KPosition() = default;

    KPosition(int64_t Position)
    {
        N = Position / 10;
        M = Position % 10;
    }

    [[nodiscard]] bool IsValid() const { return N < 0 || M < 0; }

    bool operator==(const KPosition& Other) const { return N == Other.N && M == Other.M; }
};


bool IsNeighborPossible(
    const int64_t CandidateN,
    const int64_t CandidateM,
    const int64_t MaxN,
    const int64_t MaxM)
{
    if (CandidateN > MaxN || CandidateM > MaxM || CandidateN < 0 || CandidateM < 0)
    {
       return false;
    }

    return true;
}

void TryToFindString(std::string& TestString, std::unordered_map<std::string, std::pair<size_t, bool>>& WordsMap)
{
    const auto Itr = WordsMap.find(TestString);

    if ( Itr != WordsMap.end())
    {
       Itr->second.second = true;
    }
}

void TryToAddNeighbor(
    const int64_t MaxN,
    const int64_t MaxM,
    const int64_t CandidateN,
    const int64_t CandidateM,
    const int64_t CellPosition,
    std::vector<std::vector<int64_t>>& Neighbors,
    const std::vector<std::vector<char>>& Table,
    std::vector<int64_t>& TempNeighbors)
{
    if (IsNeighborPossible(CandidateN, CandidateM, MaxN, MaxM))
    {
        if (Table[CandidateN][CandidateM] != ' ')
        {
            const int64_t CandidateNeighbor = 10 * CandidateN + CandidateM;

            --Neighbors[CandidateNeighbor][CellPosition];
            ++Neighbors[CellPosition][CandidateNeighbor];

            TempNeighbors.push_back(CandidateNeighbor);
        }
    }
}


bool IsCellEmpty(const char Char)
{
    return Char == ' ';
}


void CreateNeighbors(
    const int64_t MaxN,
    const int64_t MaxM,
    const KPosition Position,
    std::vector<std::vector<int64_t>>& Neighbors,
    const std::vector<std::vector<char>>& Table,
    std::vector<int64_t>& TempNeighbors)
{
    const int64_t Candidate0N = Position.N - 1;
    const int64_t Candidate0M = Position.M;

    const int64_t Candidate1N = Position.N + 1;
    const int64_t Candidate1M = Position.M;

    const int64_t Candidate2N = Position.N;
    const int64_t Candidate2M = Position.M + 1;

    const int64_t Candidate3N = Position.N;
    const int64_t Candidate3M = Position.M - 1;

    const int64_t CellPosition = 10 * Position.N + Position.M;

    TryToAddNeighbor(MaxN, MaxM, Candidate0N, Candidate0M, CellPosition, Neighbors, Table, TempNeighbors);
    TryToAddNeighbor(MaxN, MaxM, Candidate1N, Candidate1M, CellPosition, Neighbors, Table, TempNeighbors);
    TryToAddNeighbor(MaxN, MaxM, Candidate2N, Candidate2M, CellPosition, Neighbors, Table, TempNeighbors);
    TryToAddNeighbor(MaxN, MaxM, Candidate3N, Candidate3M, CellPosition, Neighbors, Table, TempNeighbors);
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


void SearchForCell(
    const KPosition& CellPosition,
    const std::unordered_map<std::string, std::pair<int64_t, bool>>& WordsMap,
    const std::vector<std::vector<char>>& Table)
{
    const int64_t MaxN = (int64_t)Table.size() - 1;
    const int64_t MaxM = (int64_t)Table[0].size() - 1;

    std::vector<std::vector<int64_t>> Visited;
    Visited.reserve(MaxN);

    for (size_t Index = 0; Index <= MaxN; ++Index)
    {
        Visited.emplace_back(std::vector<int64_t>(MaxM, 0));
    }

    std::vector<std::vector<int64_t>> Neighbors;
    Neighbors.reserve(MaxN * MaxM);

    for (size_t Index = 0; Index <= MaxN * MaxM; ++Index)
    {
        Neighbors.emplace_back(std::vector<int64_t>(MaxN * MaxM, 0));
    }

    std::string TestString;

    if (Table[CellPosition.N][CellPosition.M] == ' ')
    {
        return;
    }

    int64_t StartCellIndex = 10 * CellPosition.N + CellPosition.M;

    Visited[CellPosition.N][CellPosition.M] = 1;

    TestString.push_back(Table[CellPosition.N][CellPosition.M]);

    std::queue<int64_t> Queue;

    Queue.push(StartCellIndex);

    std::vector<int64_t> TempNeighbors;
    TempNeighbors.reserve(4);

    CreateNeighbors(MaxN, MaxM, CellPosition, Neighbors, Table, TempNeighbors);

    for (const auto& NIndex : TempNeighbors)
    {
        KPosition NeighborPosition(NIndex);
        if (Visited[NeighborPosition.N][NeighborPosition.M] == 0)
        {
            Queue.push(StartCellIndex);

            Visited[NeighborPosition.N][NeighborPosition.M] = 1;
        }

    }

    while (!Queue.empty())
    {
        const int64_t& NeighborIndex = Queue.front();
        Queue.pop();

        TempNeighbors.clear();

        KPosition Position(NeighborIndex);

        const char Char = Table[Position.N][Position.M];

        if ( Char == ' ')
        {
            std::printf("ERROR Char can't be ' '");
        }

        TestString.push_back(Char);

        CreateNeighbors(MaxN, MaxM, CellPosition, Neighbors, Table, TempNeighbors);

        for (const auto& NIndex : TempNeighbors)
        {
            KPosition NeighborPosition(NIndex);
            if ( Visited[NeighborPosition.N][NeighborPosition.M] == 0)
            {
                Queue.push(NeighborIndex);

                Visited[NeighborPosition.N][NeighborPosition.M] = 1;
            }
        }
    }
}

bool ProcessTable(const std::vector<std::vector<char>>& Table, std::vector<std::string>& Words)
{

    if (!ValidateTableAndWords(Table, Words))
    {
        return false;
    }

    // правя ънордер мап пазя думата фалсе и ако я нмаеря правя тру пазя и
    // индекса накрая ще обходя картата и ще запиша само тези които ги има ще сортирам по индекс и ще изтрия от вектора със свап по последнияте лементи
    std::unordered_map<std::string, std::pair<int64_t, bool>> WordsMap;

    InitWordMap(WordsMap, Words);

    KPosition StartPosition;
    StartPosition.N = 5;
    StartPosition.M = 0;

    SearchForCell(StartPosition,  WordsMap, Table);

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
    Table[4][2] = 'I';
    Table[3][2] = 'H';
    Table[2][2] = 'M';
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

    ProcessTable(Table, Words);

    return 0;
}
