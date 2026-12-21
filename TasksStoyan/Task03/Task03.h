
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
    uint32_t Width;
    uint32_t Height;
    uint32_t Size;

    std::vector<std::vector<Pixel>> Pixels;

public:
    Texture(uint32_t InWidth, uint32_t InHeight);

    [[nodiscard]] const std::vector<std::vector<Pixel>>& GetPixels() const { return Pixels; }


    void Print(  );


    const bool operator==(const Texture& Other) const;

    const Pixel operator[](uint32_t P[2]);



private:
};










int main()
{






    return 0;
}