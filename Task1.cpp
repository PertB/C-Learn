
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <string_view>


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
std::string BlueEncryption(
    std::string& DecryptedString,
    std::unordered_map<char, std::string>& EncryptionMap)
{
    std::string EncryptedString;
    EncryptedString.reserve(DecryptedString.length()*5);

    for (const char& DChar : DecryptedString)
    {
        auto Itr = EncryptionMap.find(DChar);

        //Ако нямаме съвпадение не криптираме
        if (Itr == EncryptionMap.end())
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


std::string BlueDecryption(const std::string& EncryptedString, const std::unordered_map<std::string, char>& DecryptionMap)
{
    if (EncryptedString.empty() || EncryptedString.length() < 1000)
    {
        return "Bad String";
    }

    std::string DecryptedString;
    DecryptedString.reserve(DecryptedString.length() / 5);

    size_t EncryptedStringLength = EncryptedString.length();

    size_t Position = 0;

    size_t MaxTestChars = 10;

    while (Position < EncryptedStringLength)
    {
        if (EncryptedStringLength - Position < 10)
        {
            MaxTestChars = EncryptedStringLength - Position;
        }

        std::string TestEncryptedString;
        TestEncryptedString.reserve(MaxTestChars);

        bool bFindEncryptedString = false;

        for (size_t Index = MaxTestChars; MaxTestChars > 0; --Index)
        {
            TestEncryptedString.clear();

            for (size_t CharIndex = Position; CharIndex < MaxTestChars; ++CharIndex)
            {
                TestEncryptedString += (EncryptedString[CharIndex]);
            }

            auto Itr = DecryptionMap.find(TestEncryptedString);
            if (Itr == DecryptionMap.end())
            {
                continue;
            }
            if (bFindEncryptedString)
            {
                return "BadString";
            }

            bFindEncryptedString = true;

            DecryptedString += Itr->second;
            Position += MaxTestChars;
        }

        if (!bFindEncryptedString)
        {
            DecryptedString += EncryptedString[Position];
            ++Position;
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


void PrintEncriptionMap(const std::unordered_map<char, std::string>& EncriptionMap)
{
    for (const auto& [first, second] : EncriptionMap)
    {
        std::printf("%c -> %s\n", first, second.c_str());
    }
}

void PrintDecryptionMap(std::unordered_map<std::string, char>& DecryptionMap)
{
    for (const auto& [first, second] : DecryptionMap)
    {
        std::printf("%s -> %c\n", first.c_str(), second);
    }
}


bool ProccesInputK(
    std::unordered_map<char, std::string>& EncryptionMap,
    std::unordered_map<std::string, char>& DecryptionMap)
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
        const auto Itr = EncryptionMap.find(Key[0]);

        if (Itr != EncryptionMap.end())
        {
            std::printf(
                "Warning Incorrect Input - The provided key exists. "
                "Existing %c -> %s will be overwritten with the new one %c -> %s.\n",
                Itr->first, Itr->second.c_str(), Key[0], Value.c_str());
        }

        EncryptionMap.insert({Key[0], Value});
        DecryptionMap.insert({Value, Key[0]});

    }

    return true;
}

bool ProccesInputN(std::vector<std::string>& DecryptionStrings)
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

    DecryptionStrings.reserve(N);

    for (size_t I = 0; I < N; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        if (Input.length() > 1000)
        {
            std::printf("Warning Incorrect Input for N - The string must be less than 1000 characters.\n");
            return false;
        }

        DecryptionStrings.push_back(Input);
    }

    return true;
}

bool ProccesInputM(std::vector<std::string>& EncryptionStrings)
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

    EncryptionStrings.reserve(M);

    for (size_t I = 0; I < M; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        if (Input.length() > 1000)
        {
            std::printf("Warning Incorrect Input for M - The string must be less than 1000 characters.\n");
            return false;
        }

        EncryptionStrings.push_back(Input);
    }

    return true;
}



int main()
{
    std::unordered_map<char, std::string> EncryptionMap;
    std::unordered_map<std::string, char> DecryptionMap;

    std::vector<std::string> DecryptionStrings;  // N
    std::vector<std::string> EncryptionStrings;  // M




    if (!ProccesInputK(EncryptionMap, DecryptionMap))
    {
        return 1;
    }

    if (EncryptionMap.empty())
    {
        std::printf("EncryptionMap is empty\n");
        return 1;
    }

    if (!ProccesInputN(DecryptionStrings))
    {

    }

    if (!ProccesInputM(EncryptionStrings))
    {
        return 1;
    }


    for (const auto& String : DecryptionStrings)
    {
        std::printf("%s\n", String.c_str());
    }

    for (const auto& String : EncryptionStrings)
    {
        std::printf("%s\n", String.c_str());
    }

    for (const auto& String : DecryptionStrings)
    {
        std::printf("%s\n", String.c_str());
    }

   // PrintEncriptionMap(EncryptionMap);
   // PrintDecryptionMap(DecryptionMap);


    return 0;
}
