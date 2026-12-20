#include <array>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

struct KCellPosition
{
    int64_t N = -1;
    int64_t M = -1;

    [[nodiscard]] bool IsValid() const { return N < 0 || M < 0; }

    bool operator==(const KCellPosition& Other) const { return N == Other.N && M == Other.M; }

};

struct КNeighbor
{
    int64_t CellIndex = -1;
    bool IsVisited = false;
};


struct KCell
{
    KCellPosition Position;

    bool IsVisited = false;

    std::vector<КNeighbor> Neighbors;

    KCell() = default;

    KCell(const KCellPosition& Position) : Position(Position) {}

    void AddUniqueNeighbor(const КNeighbor& Neighbor)
    {

        for (const auto& N : Neighbors)
        {
            if (N.CellIndex == Neighbor.CellIndex)
            {
                return;
            }
        }

        Neighbors.push_back(Neighbor);
    };

    bool MarkNeighborVisited(const КNeighbor& Neighbor)
    {
        for (auto& N : Neighbors)
        {
            if (N.CellIndex == Neighbor.CellIndex)
            {
                N.IsVisited = true;
                return true;
            }
        }

        return false;
    }

    [[nodiscard]] bool ContainNeighbor(const int64_t Neighbor) const
    {
        for (const auto& N : Neighbors)
        {
            if (N.CellIndex == Neighbor)
            {
                return true;
            }
        }

        return false;
    }

    bool operator==(const KCell& Other) const { return Position == Other.Position; }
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



bool IsCellEmpty(const char Char)
{
    return Char == ' ';
}

int64_t FindOrCreateCell(std::vector<KCell>& Cells, int64_t CandidateN, int64_t CandidateM)
{

    for (size_t I = 0; I < Cells.size(); ++I)
    {
        if (Cells[I].Position.N == CandidateN && Cells[I].Position.M == CandidateM)
        {
            return I;
        }
    }

    Cells.emplace_back(KCellPosition{CandidateN, CandidateM});

    return (int64_t)Cells.size() - 1;
}


void CreateNeighbors(
    const int64_t MaxN,
    const int64_t MaxM,
    const int64_t CellIndex,
    std::vector<KCell>& Cells,
    const std::vector<std::vector<char>>& Table)
{
    int64_t Candidate0N = Cells[CellIndex].Position.N - 1;
    int64_t Candidate0M = Cells[CellIndex].Position.M;

    int64_t Candidate1N = Cells[CellIndex].Position.N + 1;
    int64_t Candidate1M = Cells[CellIndex].Position.M;

    int64_t Candidate2N = Cells[CellIndex].Position.N;
    int64_t Candidate2M = Cells[CellIndex].Position.M + 1;

    int64_t Candidate3N = Cells[CellIndex].Position.N;
    int64_t Candidate3M = Cells[CellIndex].Position.M - 1;

    if (IsNeighborPossible(Candidate0N, Candidate0M, MaxN, MaxM))
    {
        if (Table[Candidate0N][Candidate0M] != ' ')
        {
            const int64_t NeighborIndex = FindOrCreateCell(Cells, Candidate0N, Candidate0M);

           КNeighbor Neighbor = {NeighborIndex, false};

            if (Cells[CellIndex].ContainNeighbor(NeighborIndex))
            {
                Neighbor.IsVisited = true;
            }

            Cells[CellIndex].AddUniqueNeighbor(Neighbor);
        }
    }

    if (IsNeighborPossible(Candidate1N, Candidate1M, MaxN, MaxM))
    {
        if (Table[Candidate1N][Candidate1M] != ' ')
        {
            const int64_t NeighborIndex = FindOrCreateCell(Cells, Candidate1N, Candidate1M);

            КNeighbor Neighbor = {NeighborIndex, false};

            if (Cells[CellIndex].ContainNeighbor(NeighborIndex))
            {
                Neighbor.IsVisited = true;
            }

            Cells[CellIndex].AddUniqueNeighbor(Neighbor);
        }
    }

    if (IsNeighborPossible(Candidate2N, Candidate2M, MaxN, MaxM))
    {
        if (Table[Candidate1N][Candidate2M] != ' ')
        {
            const int64_t NeighborIndex = FindOrCreateCell(Cells, Candidate2N, Candidate2M);

            КNeighbor Neighbor = {NeighborIndex, false};

            if (Cells[CellIndex].ContainNeighbor(NeighborIndex))
            {
                Neighbor.IsVisited = true;
            }

            Cells[CellIndex].AddUniqueNeighbor(Neighbor);
        }
    }

    if (IsNeighborPossible(Candidate3N, Candidate3M, MaxN, MaxM))
    {
        if (Table[Candidate1N][Candidate1M] != ' ')
        {
            const int64_t NeighborIndex = FindOrCreateCell(Cells, Candidate3N, Candidate3M);

            КNeighbor Neighbor = {NeighborIndex, false};

            if (Cells[CellIndex].ContainNeighbor(NeighborIndex))
            {
                Neighbor.IsVisited = true;
            }

            Cells[CellIndex].AddUniqueNeighbor(Neighbor);
        }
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

void InitWordMap(std::unordered_map<std::string, std::pair<size_t, bool>>& WordsMap, std::vector<std::string>& Words)
{
    WordsMap.reserve(Words.size());

    for (size_t Index = 0; Index < Words.size(); ++Index)
    {
        std::pair<std::string, std::pair<size_t, bool>> Word(Words[Index], {Index, false});
        WordsMap.insert(Word);
    }
}



void SearchForCell(
    const KCellPosition& CellPosition,
    const std::unordered_map<std::string, std::pair<size_t, bool>>& WordsMap,
    const std::vector<std::vector<char>>& Table)
{
    const int64_t MaxN = (int64_t)Table.size() - 1;
    const int64_t MaxM = (int64_t)Table[0].size() - 1;

    std::vector<std::vector<size_t>> NumVisited;
    NumVisited.reserve(MaxN);

    for (size_t Index = 0; Index < MaxN; ++Index)
    {
        NumVisited.emplace_back(std::vector<size_t>(MaxM, 0));
    }

    std::vector<KCell> Cells;
    Cells.reserve(MaxN * MaxM);

    std::string TestString;

    if (Table[CellPosition.N][CellPosition.M] == ' ')
    {
        return;
    }

    KCell StartCell(CellPosition);
    Cells.push_back(StartCell);

    int64_t StartCellIndex = 0;

    TestString.push_back(Table[CellPosition.N][CellPosition.M]);

    CreateNeighbors(MaxN, MaxM, StartCellIndex, Cells, Table);

    std::queue<КNeighbor> Queue;

    std::vector<КNeighbor>& StartCellNeighbors = StartCell.Neighbors;

    for (const auto& Neighbor : StartCellNeighbors)
    {
        Queue.push(Neighbor);
    }

    while (!Queue.empty())
    {
        const КNeighbor& Neighbor = Queue.front();

        KCell& Cell = Cells[Neighbor.CellIndex];

        const char Char = Table[Cell.Position.N][Cell.Position.M];

        if ( Char == ' ')
        {
            std::printf("ERROR Char can't be ' '");
        }

        TestString.push_back(Char);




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
    std::unordered_map<std::string, std::pair<size_t, bool>> WordsMap;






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
