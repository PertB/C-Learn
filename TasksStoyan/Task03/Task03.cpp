//
// Copyright (c) 2026 Stoyan Dimitrov. All rights reserved.
// Part of the Kristeni® project.
// Created by Stoyan Dimitrov on 2026-12-21.
//
#include "Task03.h"


Texture::Texture(const uint32_t InWidth, const uint32_t InHeight) : Width(InWidth), Height(InHeight), Size(InWidth * InHeight)
{
    Pixels.resize(Height);
    for (auto& Row : Pixels)
    {
        Row.resize(Width);
    }
}

const bool Texture::operator==(const Texture& Other) const
{
    const std::vector<std::vector<Pixel>>& OtherPixels = Other.GetPixels();

    if (OtherPixels.size() != this->Pixels.size())
    {
        return false;
    }

    for (size_t Height = 0; Height < this->Pixels.size(); ++Height)
    {
        const std::vector<Pixel>& ThisRow =  this->Pixels[Height];
        const std::vector<Pixel>& OtherRow = OtherPixels[Height];

        if (ThisRow.size() != OtherRow.size())
        {
            return false;
        }

        for (size_t Width = 0; Width < ThisRow.size(); ++Width)
        {
            if (ThisRow[Width] != OtherRow[Width])
            {
                return false;
            }
        }
    }

    return true;
}

// Не знам как да върна грешка ако пиксела е извън границите
const Pixel Texture::operator[](uint32_t P[2])
{
    return Pixels[P[0]][P[1]];
}




