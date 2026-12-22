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

Texture::Texture(const Texture& Other) : Width(Other.Width), Height(Other.Height), Size(Other.Size), Pixels(Other.Pixels)
{

}

// Texture::Texture(const Texture&& Other) : Width(Other.Width), Height(Other.Height), Size(Other.Size), Pixels(std::move(Other.Pixels))
// {
// }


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

Texture& Texture::operator=(const Texture& Other) noexcept
{

    if (this != &Other)
    {
        this->SetWidth(Other.GetWidth());
        this->SetHeight(Other.GetHeight());
        this->Size = Other.GetSize();
        this->Pixels = Other.Pixels;
    }
    return *this;

}

Texture& Texture::operator=(Texture&& Other) noexcept
{
    if (this != &Other)
    {
        this->SetWidth(Other.GetWidth());
        this->SetHeight(Other.GetHeight());
        this->Size = Other.GetSize();
        this->Pixels = std::move(Other.Pixels);
    }

    return *this;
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

bool Sprite::TryToGetPixel(uint64_t PixelHeight, uint64_t PixelWidth, Pixel &OutPixel) const
{
    if (PixelHeight > this->Height || PixelWidth > this->Width)
    {
        return false;
    }

    OutPixel = Pixels[PixelHeight][PixelWidth];

    return true;
}

// ============================================ Transform===============================================

Transform::Transform(const Sprite& InSprite) : Texture(InSprite.GetWidth(), InSprite.GetHeight()), Sprite_(InSprite)
{

}

void Transform::Scale(float Factor)
{
    if (Factor <= 0)
    {
        return;
    }

    const uint64_t ScaleFactor = static_cast<uint64_t>(roundf(Factor));

    this->Width *= ScaleFactor;
    this->Height *= ScaleFactor;

    std::vector<std::vector<Pixel>> ScaleTexture;
    ScaleTexture.reserve(Height);

    for (uint64_t i = 0; i < Height; ++i)
    {
        ScaleTexture[i].reserve(Width);
        for (uint64_t j = 0; j < Width; ++j)
        {
            const Pixel OriginalPixel = Pixels[i / ScaleFactor][j / ScaleFactor];
            ScaleTexture[i].push_back(OriginalPixel);
        }
    }


}

// void Transform::Negate()
// {
//     for (uint64_t i = 0; i < Height; ++i)
//     {
//         for (uint64_t j; j < Width; ++j)
//         {
//             Pixels[i][j] = -1*Pixels[i][j];
//         }
//     }
// }





