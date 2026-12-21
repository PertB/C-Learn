//
// Copyright (c) 2026 Stoyan Dimitrov. All rights reserved.
// Part of the Kristeni® project.
// Created by Stoyan Dimitrov on 2026-12-21.
//
#include "Task03.h"

#include <assert.h>


Texture::Texture(const uint32_t InWidth, const uint32_t InHeight) : Width(InWidth), Height(InHeight), Size(InWidth * InHeight)
{
    Pixels.reserve(Height);
    for (auto& Row : Pixels)
    {
        Row.reserve(Width);
    }
}


bool Texture::TryToSetPixel(uint64_t PixelHeight, uint64_t PixelWidth, const Pixel& InPixel)
{
    if (PixelHeight >= this->Height || PixelWidth >= this->Width)
    {
        return false;
    }

    Pixels[PixelHeight][PixelWidth] = InPixel;

    return true;
}

void Texture::Print(const uint64_t StartH, const uint64_t StartW, std::vector<std::vector<Pixel>>& Screen)
{
    const uint64_t ScreenHeight = Screen.size();
    const uint64_t ScreenWidth = Screen[0].size();

    if (StartH >= ScreenHeight || StartW >= ScreenWidth)
    {
        return;
    }

    for (uint64_t H = 0; H < ScreenHeight; ++H)
    {
        for (uint64_t W = 0; W < ScreenWidth; ++W)
        {
            Screen[H][W] = Pixels[H][W];
        }
    }
}

const bool Texture::operator==(const Texture& Other) const
{
    const std::vector<std::vector<Pixel>>& OtherPixels = Other.GetPixels();

    if (OtherPixels.size() != this->Pixels.size())
    {
        return false;
    }

    for (size_t H = 0; H < this->Pixels.size(); ++H)
    {
        const std::vector<Pixel>& ThisRow =  this->Pixels[H];
        const std::vector<Pixel>& OtherRow = OtherPixels[H];

        if (ThisRow.size() != OtherRow.size())
        {
            return false;
        }

        for (size_t W = 0; W < ThisRow.size(); ++W)
        {
            if (ThisRow[W] != OtherRow[W])
            {
                return false;
            }
        }
    }

    return true;
}

// Не знам как да върна грешка ако пиксела е извън границите
const Pixel Texture::operator[](uint32_t P[2]) const
{
    return Pixels[P[0]][P[1]];
}


 // ============================================ Sprite ===============================================

Sprite::Sprite(std::vector<std::vector<Pixel>>&& InPixels, const uint64_t InWidth, const uint64_t InHeight)
        : Texture(InWidth, InHeight)
{
    assert(InWidth * InHeight < 1000000);

    Pixels = std::move(InPixels);
}

void Sprite::GetPixel(const uint32_t P[2])
{


}




