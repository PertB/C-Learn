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


/* Когато проверявам при декриптиране има кофти уловка ако някой чар ми присъства в стринг трябва да го разгранича, първоначална идея е когато намеря съвпадение
 * трия само че в какъв ред? Може би първо търся стринговете и ги подменям и после търся вече чар по чар.
 * Да намеря функциите които търсят и намира стринг в стринг :)
 */

void BlueЕncrypt(std::unordered_map<char, std::string>& Map)
{







}

void Input(std::unordered_map<char, std::string>& Map)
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

        if (Key.length() == 1)
        {
            Map.insert({Key[0], Value});
        }

        else
        {
            std::printf("Invalid Key - The key must be a single char\n");
        }

        if (Value.length() > 10)
        {
            std::printf("Invalid Value - The Value must be max 10 chars\n");
        }
    }
}


int main()
{
    std::unordered_map<char, std::string> Map;

    Input(Map);



}