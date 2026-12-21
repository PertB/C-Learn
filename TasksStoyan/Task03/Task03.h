
#pragma once
#include <cstdint>
#include <vector>

struct Pixel
{
    uint8_t Red = 0;
    uint8_t Green = 0;
    uint8_t Blue = 0;

    Pixel(const uint8_t InRed, const uint8_t InGreen, const uint8_t InBlue) : Red(InRed), Green(InGreen), Blue(InBlue) {}

    bool operator==(const Pixel& Other) const
    {
        if (this->Red == Other.Red && this->Green == Other.Green && this->Blue == Other.Blue)
        {
            return true;
        }

        return false;
    }
};

class Texture
{

protected:
    uint64_t Width;
    uint64_t Height;
    uint64_t Size;

    std::vector<std::vector<Pixel>> Pixels;

public:
    Texture(const uint32_t InWidth, const uint32_t InHeight);

    [[nodiscard]] const std::vector<std::vector<Pixel>>& GetPixels() const { return Pixels; }

    virtual bool TryToGetPixel(uint64_t PixelHeight, uint64_t PixelWidth, Pixel& OutPixel) const = 0;

    bool TryToSetPixel(uint64_t PixelHeight, uint64_t PixelWidth, const Pixel& InPixel);

    void Print(const uint64_t StartH, const uint64_t StartW, std::vector<std::vector<Pixel>>& Screen);

    const bool operator==(const Texture& Other) const;

    const Pixel operator[](uint32_t P[2]) const;

};

// Не знам как да подам двоичен файл и как да работя с файлова система
class Sprite : public Texture
{

public:

    Sprite(std::vector<std::vector<Pixel>>&& InPixels, const uint64_t InWidth, const uint64_t InHeight);

    virtual void GetPixel(const uint32_t P[2]) override;

};




int main()
{






    return 0;
}