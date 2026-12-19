
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>



bool IsCharLetter(const char& Char)
{
    if ((Char >= 'a' && Char <= 'z') || (Char >= 'A' && Char <= 'Z'))
    {
        return true;
    }

    return false;
}

bool IsCharCapital(const char& Char)
{
    if (Char >= 'A' && Char <= 'Z')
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
    std::unordered_map<std::string, char>& DecryptMap,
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

        char DecryptedChar = Itr->second;

        DecryptedString.push_back(DecryptedChar);
        return ;
    }

    --StringLength;

    RecurseDecrypt(TestString, DecryptedString, DecryptMap, StringLength);
}


std::string BlueDecryption(const std::string& EncryptedString, std::unordered_map<std::string, char>& DecryptMap)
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

    // if (!IsStringLetters(Value))
    // {
    //     std::printf("Error Invalid Value - The Value must be a string with letters only.\n");
    //     return false;
    // }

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

bool ProcessStringLineFillMaps(
    std::string& InputStringLine,
    std::unordered_map<char, std::string>& EncryptMap,
    std::unordered_map<std::string, char>& DecryptMap)
{
    std::istringstream Iss(InputStringLine);
    std::string Key;
    std::string Value;
    std::string Invalid;

    if (!(Iss >> Key))
    {
        std::printf("ERROR Incorrect Input - The line must be whit two strings.");
        return false;
    }

    if (!(Iss >> Value))
    {
        std::printf("ERROR Incorrect Input - The line must be whit two strings.");
        return false;
    }

    if (Iss >> Invalid)
    {
        std::printf("ERROR Incorrect Input - The line must be whit two strings.");
        return false;
    }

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

    bool bIsKeyCapital = IsCharCapital(Key[0]);

    EncryptMap.insert({Key[0], Value});

    if (bIsKeyCapital)
    {
        char K = Key[0] + 32;
        EncryptMap.insert({K, Value});
    }
    else
    {
        char K = Key[0] - 32;
        EncryptMap.insert({K, Value});
    }

    DecryptMap.insert({Value, Key[0]});

    return true;
}

bool ProcessInputK(
        std::unordered_map<char, std::string>& EncryptMap,
        std::unordered_map<std::string, char>& DecryptMap)
{
    int64_t K;
    std::cin >> K;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for K - The Number K must be a positive integer\n");
        return false;
    }

    std::cin.ignore();

    if (K <= 0)
    {
        std::printf("Warning Incorrect Input for K - The Number K must be a positive integer\n");
        return false;
    }

    for (size_t I = 0; I < K; ++I)
    {
        std::string InputString;
        std::getline(std::cin, InputString);

        if (!ProcessStringLineFillMaps(InputString, EncryptMap, DecryptMap))
        {
            return false;
        }

    }

    return true;
}

bool ProcessInputN(std::vector<std::string>& DecryptedStrings)
{
    int64_t N;
    std::cin >> N;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for N - The Number N must be a positive integer.\n");
        return false;
    }

    std::cin.ignore();

    if (N <= 0)
    {
        std::printf("Warning Incorrect Input for N - The Number N must be a positive integer\n");
        return false;
    }

    DecryptedStrings.reserve(N);

    for (size_t I = 0; I < N; ++I)
    {
        std::string InputString;
        std::getline(std::cin, InputString);

        if (InputString.length() > 1000)
        {
            std::printf("Warning Incorrect Input for N - The string must be less than 1000 characters.\n");
            return false;
        }

        DecryptedStrings.push_back(InputString);
    }

    return true;
}

bool ProcessInputM(std::vector<std::string>& EncryptedStrings)
{
    int64_t M;
    std::cin >> M;

    // проверявам дали входа е цяло положително число
    if (std::cin.fail())
    {
        std::printf("Warning Incorrect Input for M - The Number M must be a positive integer.\n");
        return false;
    }

    std::cin.ignore();

    if (M <= 0)
    {
        std::printf("Warning Incorrect Input for M - The Number M must be a positive integer\n");
        return false;
    }

    EncryptedStrings.reserve(M);

    for (size_t I = 0; I < M; ++I)
    {
        std::string InputString;
        std::getline(std::cin, InputString);

        if (InputString.length() > 1000)
        {
            std::printf("Warning Incorrect Input for M - The string must be less than 1000 characters.\n");
            return false;
        }

        EncryptedStrings.push_back(InputString);
    }

    return true;
}

void TestAssignment(
    std::unordered_map<char, std::string>& EncryptMap,
    std::unordered_map<std::string, char>& DecryptMap,
    std::vector<std::string>& EncryptedStrings,  // N
    std::vector<std::string>& DecryptedStrings)  // M)
{

    std::string S0("i ala");
    std::string S1("l bala");
    std::string S2("d cana");
    std::string S3("e h");
    std::string S4("t disco");
    std::string S5("o electro");
    std::string S6("c pro");
    std::string S7("a some");

    ProcessStringLineFillMaps(S0, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S1, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S2, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S3, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S4, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S5, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S6, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S7, EncryptMap, DecryptMap);

    DecryptedStrings.emplace_back("i l0ve to code!");
    EncryptedStrings.emplace_back("ala somem discoelectroelectro proelectroelectrobala!");
}

void TestAssignment1(
    std::unordered_map<char, std::string>& EncryptMap,
    std::unordered_map<std::string, char>& DecryptMap,
    std::vector<std::string>& EncryptedStrings,  // N
    std::vector<std::string>& DecryptedStrings)  // M)
{
    //My life for Aiur!
    //Ay Bfe cor Ad

    std::string S0("M bangaranga");
    std::string S1("y lqlqlq");
    std::string s2("L tralala");
    std::string s3("A &lkjn");
    std::string s4("r ooooops");

    ProcessStringLineFillMaps(S0, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(S1, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(s2, EncryptMap, DecryptMap);
    ProcessStringLineFillMaps(s3, EncryptMap, DecryptMap);

    //"vy Bfe cor Ad"//
    DecryptedStrings.emplace_back("My life for Aiur!");
    EncryptedStrings.emplace_back("bangarangalqlqlq tralalaife for &lkjniur!");
}

int main()
{
    std::unordered_map<char, std::string> EncryptMap;
    std::unordered_map<std::string, char> DecryptMap;

    std::vector<std::string> DecryptedStrings;  // N
    std::vector<std::string> EncryptedStrings;  // M

    if (!ProcessInputK(EncryptMap, DecryptMap))
    {
        return 1;
    }

    if (EncryptMap.empty())
    {
        std::printf("EncryptionMap is empty\n");
        return 1;
    }

    if (!ProcessInputN(DecryptedStrings))
    {
        return 1;
    }

    if (!ProcessInputM(EncryptedStrings))
    {
        return 1;
    }

    //TestAssignment(EncryptMap, DecryptMap,  EncryptedStrings, DecryptedStrings);

    for (const auto& DString : DecryptedStrings)
    {
        std::string OutputEncrString = BlueEncryption(DString, EncryptMap);
        std::printf("%s\n", OutputEncrString.c_str());
    }


    for (const auto& EString : EncryptedStrings)
    {
        std::string OutputDecrString = BlueDecryption(EString, DecryptMap);
        std::printf("%s\n", OutputDecrString.c_str());
    }

    // std::printf("\n============================================\n");
    //
    // PrintEncriptionMap(EncryptMap);
    //
    // std::printf("\n============================================\n");
    //
    // PrintDecryptionMap(DecryptMap);

    return 0;
}
