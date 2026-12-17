//
// Copyright (c) 2026 Stoyan Dimitrov. All rights reserved.
// Part of the Kristeni® project.
// Created by Stoyan Dimitrov on 2026-12-16.
//

#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <string_view>


/* Когато проверявам при декриптиране има кофти уловка ако някой чар ми присъства в стринг трябва да го разгранича,
 * първоначална идея е когато намеря съвпадение
 * трия само че в какъв ред? Може би първо търся стринговете и ги подменям и после търся вече чар по чар.
 * Да намеря функциите които търсят и намира стринг в стринг :)
 * Ще си нпиша функция която да тръси стринг в стринг и първо проверявам за стринг в стринга и няма да трия защото това щше ми пренарежда стринга ами ще
 * си сложа един масим за в който да маррирам кое вече съм проверил
 * !!! При вкарване на ключ и стойност в мапа да проверя дали вече го няма и ако го има да реша дали да го заменя.
 * а обработя празни входни данни
 */

void BlueEncrypt(std::unordered_map<char, std::string> &Map)
{
}

void PrintMap(const std::unordered_map<char, std::string> &Map)
{
    for (const auto &Pair: Map)
    {
        std::printf("%c -> %s\n", Pair.first, Pair.second.c_str());
    }
}

bool ValidateInputLine(const std::string& Key, const std::string& Value)
{
    if (Key.empty() || Key.length() > 1)
    {
        std::printf("Warning - Invalid Key - The key must be a single char\n");
        return false;
    }

    if (Value.empty())
    {
        std::printf("Warning - Invalid Value - The value must be a non-empty string\n");
        return false;
    }

    if (Value.length() > 10)
    {
        std::printf("Invalid Value - The Value must be max 10 chars\n");
        return false;
    }

    return true;
}

void Input(std::unordered_map<char, std::string> &Map)
{
    size_t K;
    std::cin >> K;
    std::cin.ignore();

    for (size_t I = 0; I < K; ++I)
    {
        std::string Input;
        std::getline(std::cin, Input);

        std::istringstream Iss(Input);
        std::string Key;
        std::string Value;
        Iss >> Key >> Value;




        const auto Itr = Map.find(Key[0]);

        if (Itr != Map.end())
        {
            std::printf(
                "Warning - The provided key exists\nWarning - Existing key %c -> %s will be overwritten with the new one %c -> %s.\n",
                Itr->first, Itr->second.c_str(), Key[0], Value.c_str());
        }

        if (Itr == Map.end())
        {
            Map.insert({Key[0], Value});
        }
        else
        {
            Itr->second = Value;
        }
    }
}


int main()
{
    std::unordered_map<char, std::string> Map;

    Input(Map);

    PrintMap(Map);
}
