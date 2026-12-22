
#pragma once
#include <cstdint>
#include <vector>

struct Pixel
{
    uint8_t Red = 0;
    uint8_t Green = 0;
    uint8_t Blue = 0;

    Pixel(const uint8_t InRed, const uint8_t InGreen, const uint8_t InBlue) : Red(InRed), Green(InGreen), Blue(InBlue) {}

    Pixel(const Pixel& Other) : Red(Other.Red), Green(Other.Green), Blue(Other.Blue) {}
    Pixel(Pixel&& Other) : Red(Other.Red), Green(Other.Green), Blue(Other.Blue) {}

    bool operator==(const Pixel& Other) const
    {
        if (this->Red == Other.Red && this->Green == Other.Green && this->Blue == Other.Blue)
        {
            return true;
        }

        return false;
    }

    Pixel& operator=(const Pixel& Other)
    {
        this->Red = Other.Red;
        this->Green = Other.Green;
        this->Blue = Other.Blue;

        return *this;
    }

    Pixel& operator=(const Pixel&& Other)
    {
        this->Red = Other.Red;
        this->Green = Other.Green;
        this->Blue = Other.Blue;

        return *this;
    }

    Pixel& operator*(const Pixel& Other)
    {
        this->Red *= Other.Red;
        this->Green *= Other.Green;
        this->Blue *= Other.Blue;

        return *this;
    }

    Pixel& operator *= (const Pixel& Other)
    {
        this->Red *= Other.Red;
        this->Green *= Other.Green;
        this->Blue *= Other.Blue;

        return *this;
    }

    ~Pixel() = default;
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

    Texture(const Texture& Other);
    Texture(Texture&& Other);

    [[nodiscard]] uint64_t GetWidth() const { return Width; }
    [[nodiscard]] uint64_t GetHeight() const { return Height; }
    [[nodiscard]] uint64_t GetSize() const { return Size; }

    void SetWidth(const uint64_t InWidth) { Width = InWidth; }
    void SetHeight(const uint64_t InHeight) { Height = InHeight; }
    void SetSize(const uint64_t InSize) { Size = InSize; }

    // void SetPixels(const std::vector<std::vector<Pixel>>& InPixels) { Pixels = InPixels; }
    // void SetPixels(std::vector<std::vector<Pixel>>&& InPixels) { Pixels = std::move(InPixels); }

    [[nodiscard]] const std::vector<std::vector<Pixel>>& GetPixels() const { return Pixels; }

    virtual bool TryToGetPixel(uint64_t PixelHeight, uint64_t PixelWidth, Pixel& OutPixel) const = 0;

    bool TryToSetPixel(uint64_t PixelHeight, uint64_t PixelWidth, const Pixel& InPixel);

    void Print(const uint64_t StartH, const uint64_t StartW, std::vector<std::vector<Pixel>>& Screen);

    const bool operator==(const Texture& Other) const;

    Texture& operator=(const Texture& Other) noexcept;
    Texture& operator=(Texture&& Other) noexcept;

    const Pixel operator[](uint32_t P[2]) const;

    virtual ~Texture() = default;
};

// Не знам как да подам двоичен файл и как да работя с файлова система
class Sprite : public Texture
{

    const std::vector<std::vector<Pixel>> OriginalPixels;

public:

    Sprite(std::vector<std::vector<Pixel>>&& InPixels, const uint64_t InWidth, const uint64_t InHeight);

    bool TryToGetPixel(uint64_t PixelHeight, uint64_t PixelWidth, Pixel& OutPixel) const override;



};


class Transform : public Texture
{
    const Sprite& Sprite_;

public:
    explicit Transform(const Sprite& InSprite);

    void Scale(float Factor);
    void Negate();



};



int main()
{






    return 0;
}