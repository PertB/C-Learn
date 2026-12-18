#include <fstream>
#include <iostream>
#include "gtest/gtest.h"
#define main Task1Main
#include "Task1.cpp"
#undef main

//https://stackoverflow.com/questions/47664294/use-googletest-with-a-function-that-gets-input-from-user-via-stdcin

// int readUserInput(std::istream& input)
// {
//     int value;
//     std::cout << "Enter a number: ";
//     input >> value;
//     return value;
// }
//
// TEST(Some, Test) {
//     std::ifstream ifs;
//     ifs.open("someFile", std::ifstream::in);
//     // in production code pass std::cin
//     std::cout << "readUserInput from std::cin: " << readUserInput(std::cin) << std::endl;
//     // in testing pass some mock data from the file (or whatever)
//     std::cout << "readUserInput from ifs: " << readUserInput(ifs) << std::endl;
//     ifs.close();
// }

uint64_t ReadUserInputNum(std::istream& input, uint64_t Num)
{
    input >> Num;
    return Num;
}


TEST(Task01, TestformAssignment)
{
    std::ifstream IfsK;
    IfsK.open("someFile", std::ifstream::in);
    size_t K = 10;
    IfsK >> K;

    std::unordered_map<char, std::string> EncryptMap;
    std::unordered_map<std::string, char> DecryptMap;

    std::vector<std::string> DecryptedStrings;  // N
    std::vector<std::string> EncryptedStrings;  // M

    ProccesInputK(EncryptMap, DecryptMap);
     ReadUserInputNum(IfsK, K);

}


