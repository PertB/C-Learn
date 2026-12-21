#include <fstream>
#include <iostream>
#include "gtest/gtest.h"
#define main Task1Main
#include "Task01.cpp"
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
// TEST(Some, Test)
// {
//     std::ifstream ifs;
//     ifs.open("someFile", std::ifstream::in);
//     // in production code pass std::cin
//     std::cout << "readUserInput from std::cin: " << readUserInput(std::cin) << std::endl;
//     // in testing pass some mock data from the file (or whatever)
//     std::cout << "readUserInput from ifs: " << readUserInput(ifs) << std::endl;
//     ifs.close();
// }

// size_t ReadUserInputNum(std::istream& input, size_t Num)
// {
//     input >> Num;
//     return Num;
// }


TEST(Task01, TestGetStringLine)
{
    std::unordered_map<char, std::string> EncryptMap;
    std::unordered_map<std::string, char> DecryptMap;

    std::string S0("asd a");
    EXPECT_FALSE(ProcessStringLineFillMaps(S0, EncryptMap, DecryptMap));

    std::string S1("a a");
    EXPECT_TRUE(ProcessStringLineFillMaps(S1, EncryptMap, DecryptMap));

    std::string S2("a a a");
    EXPECT_FALSE(ProcessStringLineFillMaps(S2, EncryptMap, DecryptMap));

    std::string S3("1 a");
    EXPECT_FALSE(ProcessStringLineFillMaps(S3, EncryptMap, DecryptMap));

    std::string S4("   ");
    EXPECT_FALSE(ProcessStringLineFillMaps(S4, EncryptMap, DecryptMap));

    std::string S5("a   ");
    EXPECT_FALSE(ProcessStringLineFillMaps(S5, EncryptMap, DecryptMap));

    std::string S6("a  12345678910 ");
    EXPECT_FALSE(ProcessStringLineFillMaps(S6, EncryptMap, DecryptMap));

    std::string S7("a 1234567891");
    EXPECT_TRUE(ProcessStringLineFillMaps(S7, EncryptMap, DecryptMap));
}

TEST(Task01, TestAssignment)
{
    std::unordered_map<char, std::string> EncryptMap;
    std::unordered_map<std::string, char> DecryptMap;
    std::vector<std::string> EncryptedStrings;  // N
    std::vector<std::string> DecryptedStrings;  // M)

    TestAssignment(EncryptMap, DecryptMap, EncryptedStrings, DecryptedStrings);

    for (const auto& DString : DecryptedStrings)
    {
        std::string OutputEnccrString = BlueEncryption(DString, EncryptMap);
        EXPECT_EQ(OutputEnccrString, "ala bala0vh discoelectro proelectrocanah!");
        std::printf("%s\n", OutputEnccrString.c_str());
    }


    for (const auto& EString : EncryptedStrings)
    {
        std::string OutputDecrString = BlueDecryption(EString, DecryptMap);
        EXPECT_EQ(OutputDecrString, "i am too cool!");
        std::printf("%s\n", OutputDecrString.c_str());
    }
}

