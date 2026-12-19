#include <iostream>
#include <vector>



bool IsNeighboorPossible(const size_t MaxN, const size_t MaxM, const size_t IndexN, const size_t indexM)
{
    if (IndexN > MaxN || indexM > MaxM || IndexN < 0 || indexM < 0)
    {
       return false;
    }

    return true;
}


// !!! За да се ползва тази функция трябва да е гарантирано че съседа е валиден, иначе лошо
char GetNeighboorData(const size_t IndexN, const size_t IndexM, const std::vector<std::vector<char>>& Table)
{
    return Table[IndexN][IndexM];
}

bool IsCharEmpty(const char Char)
{
    return Char == ' ';
}

void ProcessTablestd()
{

    //std::array<std::array<char>, 10> Table;


    //size_t MaxN = Table.size() - 1;




}


int main()
{


















    return 0;
}
