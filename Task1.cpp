
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <string_view>


void Test(
    std::unordered_map<char, std::string>& EncryptMap,
    std::unordered_map<std::string, char>& DecryptMap,
    std::vector<std::string>& EncryptedStrings,  // N
    std::vector<std::string>& DecriptedStrings)  // M)
{
    EncryptMap.insert({'i', "ala"});
    EncryptMap.insert({'l', "bala"});
    EncryptMap.insert({'d', "cana"});
    EncryptMap.insert({'e', "h"});
    EncryptMap.insert({'t', "disco"});
    EncryptMap.insert({'o', "electro"});
    EncryptMap.insert({'c', "pro"});
    EncryptMap.insert({'a', "some"});

    DecryptMap.insert({"ala", 'i'});
    DecryptMap.insert({"bala", 'L'});
    DecryptMap.insert({"cana", 'd'});
    DecryptMap.insert({"h", 'e'});
    DecryptMap.insert({"disco", 't'});
    DecryptMap.insert({"electro", 'o'});
    DecryptMap.insert({"pro", 'c'});
    DecryptMap.insert({"some", 'a'});

    DecriptedStrings.emplace_back("i l0ve to code!");

    EncryptedStrings.emplace_back("ala somem discoelectroelectro proelectroelectrobala!");
}

void TestDecryptedString(std::string& DecryptedString)
{

}


bool IsCharLetter(const char& Char)
{
    if ((Char >= 'a' && Char <= 'z') || (Char >= 'A' && Char <= 'Z'))
    {
        return true;
    }
    return false;
}

bool IsStringLetters(const std::string& String)
{
    for (const char& Char : String)
    {
        if (!IsCharLetter(Char))
        {
            return false;
        }
    }

    return true;
}

// Получавам гарантирано валиден стринг който да криптирам
std::string BlueEncryption(const std::string& DecriptedString, std::unordered_map<char, std::string>& EncryptMap)
{
    std::string EncryptedString;
    EncryptedString.reserve(DecriptedString.length()*5);

    for (const char& DChar : DecriptedString)
    {
        auto Itr = EncryptMap.find(DChar);

        //Ако нямаме съвпадение не криптираме
        if (Itr == EncryptMap.end())
        {
            EncryptedString.push_back(DChar);
            continue;
        }

        std::string EncryptValue = Itr->second;

        for (const char& EChar : EncryptValue)
        {
            EncryptedString.push_back(EChar);
        }
    }

    return EncryptedString;
}

void RecurseDecrypt(
    const std::string& TestString,
    std::string& DecryptedString,
    const std::unordered_map<std::string, char>& DecryptMap,
    size_t& StringLength)
{
    if (StringLength == 0)
    {
        return ;
    }

    std::string TempString = TestString.substr(0, StringLength);

    auto Itr = DecryptMap.find(TempString);
    if (Itr != DecryptMap.end())
    {
        DecryptedString.push_back(Itr->second);
        return ;
    }

    --StringLength;

    RecurseDecrypt(TestString, DecryptedString, DecryptMap, StringLength);
}


std::string BlueDecryption(const std::string& EncryptedString, const std::unordered_map<std::string, char>& DecryptMap)
{
    if (EncryptedString.empty() || EncryptedString.length() > 1000)
    {
        return "Bad String";
    }

    std::string DecryptedString;
    DecryptedString.reserve(DecryptedString.length() / 5);

    size_t Length = EncryptedString.length();

    size_t CharIndex = 0;

    while (CharIndex < Length)
    {
        size_t TestStringLength = 10;

        if (Length < 10)
        {
            TestStringLength = Length;
        }

        std::string TestString = EncryptedString.substr(CharIndex, TestStringLength);

        RecurseDecrypt(TestString, DecryptedString, DecryptMap, TestStringLength);

        if (TestStringLength == 0)
        {
            DecryptedString += EncryptedString[CharIndex];
            ++CharIndex;
        }

        else
        {
            CharIndex += TestStringLength;
        }

    }

    // std::string DecryptedString;
    // DecryptedString.reserve(DecryptedString.length() / 5);
    //
    // size_t StringLength = 10;
    //
    // RecurseDecrypt(EncryptedString, DecryptedString, DecryptMap, StringLength);

    return DecryptedString;
}





// Проверявам входа
// 1. Проверявам всеки гетлайн дали имам празен стринг в ключа и стойноста
// 2. Проверявам дали Стойноста не е по голяма от 10 символа
// 3. Проверявам дали ключа и стринга  имат само букви от аски таблицата.
bool ValidateInputStringLine(const std::string& Key, const std::string& Value)
{
    if (Key.empty() || Key.length() > 1)
    {
        std::printf("Error Invalid Key - The key must be a single char.\n");
        return false;
    }

    if (Value.empty())
    {
        std::printf("Error Invalid Value - The value must be a non-empty string.\n");
        return false;
    }

    if (!IsStringLetters(Value))
    {
        std::printf("Error Invalid Value - The Value must be a string with letters only.\n");
        return false;
    }

    if (Value.length() > 10)
    {
        std::printf("Error Invalid Value - The Value must be max 10 chars.\n");
        return false;
    }

    if (!IsCharLetter(Key[0]))
    {
        std::printf("Error Invalid Key - Invalid character. The key must be a letter.\n");
        return false;
    }

    return true;
}


void PrintEncriptionMap(const std::unordered_map<char, std::string>& EncriptMap)
{
    for (const auto& [first, second] : EncriptMap)
    {
        std::printf("%c -> %s\n", first, second.c_str());
    }
}

void PrintDecryptionMap(std::unordered_map<std::string, char>& DecryptMap)
{
    for (const auto& [first, second] : DecryptMap)
    {
        std::printf("%s -> %c\n", first.c_str(), second);
    }
}


bool ProccesInputK(
    std::unordered_map<char, std::string>& EncryptMap,
    std::unordered_map<std::string, char>& DecryptMap)
{
    uint64_t K;
    std::cin >> K;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for K - The Number K must be a positive integer\n");
        return false;
    }

    std::cin.ignore();

    for (size_t I = 0; I < K; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        std::istringstream Iss(Input);
        std::string Key;
        std::string Value;
        Iss >> Key >> Value;

    if (!ValidateInputStringLine(Key, Value))
    {
        return false;
    }
        const auto Itr = EncryptMap.find(Key[0]);

        if (Itr != EncryptMap.end())
        {
            std::printf(
                "Warning Incorrect Input - The provided key exists. "
                "Existing %c -> %s will be overwritten with the new one %c -> %s.\n",
                Itr->first, Itr->second.c_str(), Key[0], Value.c_str());
        }

        EncryptMap.insert({Key[0], Value});
        EncryptMap.insert({Key[0] + 32, Value});

        DecryptMap.insert({Value, Key[0]});
        DecryptMap.insert({Value, Key[0] + 32});

    }

    return true;
}

bool ProccesInputN(std::vector<std::string>& DecryptedStrings)
{
    uint64_t N;
    std::cin >> N;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for N - The Number N must be a positive integer.\n");
        return false;
    }

    std::cin.ignore();

    DecryptedStrings.reserve(N);

    for (size_t I = 0; I < N; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        if (Input.length() > 1000)
        {
            std::printf("Warning Incorrect Input for N - The string must be less than 1000 characters.\n");
            return false;
        }

        DecryptedStrings.push_back(Input);
    }

    return true;
}

bool ProccesInputM(std::vector<std::string>& EncryptedStrings)
{
    uint64_t M;
    std::cin >> M;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for M - The Number M must be a positive integer.\n");
        return false;
    }

    std::cin.ignore();

    EncryptedStrings.reserve(M);

    for (size_t I = 0; I < M; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        if (Input.length() > 1000)
        {
            std::printf("Warning Incorrect Input for M - The string must be less than 1000 characters.\n");
            return false;
        }

        EncryptedStrings.push_back(Input);
    }

    return true;
}



int main()
{
    std::unordered_map<char, std::string> EncryptMap;
    std::unordered_map<std::string, char> DecryptMap;

    std::vector<std::string> DecryptedStrings;  // N
    std::vector<std::string> EncryptedStrings;  // M

    // if (!ProccesInputK(EncryptionMap, DecryptionMap))
    // {
    //     return 1;
    // }
    //
    // if (EncryptionMap.empty())
    // {
    //     std::printf("EncryptionMap is empty\n");
    //     return 1;
    // }
    //
    // PrintEncriptionMap(EncryptionMap);
    // PrintDecryptionMap(DecryptionMap);
    //
    // if (!ProccesInputN(DecryptionStrings))
    // {
    //     return 1;
    // }
    //
    // if (!ProccesInputM(EncryptionStrings))
    // {
    //     return 1;
    // }

    Test(EncryptMap, DecryptMap, DecryptedStrings, EncryptedStrings);


    for (const auto& EString : EncryptedStrings)
    {
        std::string OutputEncrString = BlueEncryption(EString, EncryptMap);
        std::printf("%s\n", OutputEncrString.c_str());
    }

    for (const auto& DString : DecryptedStrings)
    {
        std::string  OutputDecString = BlueDecryption(DString, DecryptMap);
        std::printf("%s\n", OutputDecString.c_str());
    }

   // PrintEncriptionMap(EncryptionMap);
   // PrintDecryptionMap(DecryptionMap);

    return 0;
}
