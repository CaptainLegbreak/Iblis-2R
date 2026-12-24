// iblis: std:c++17
#include <math.h>
#include <utility>

struct Size2_14092F100
{
    int x;
    int y;
};

struct Size3_14092F100
{
    int v[3];
    int& operator[](int i) { return v[i]; }
};

struct LevelSize_14092F100
{
    Size3_14092F100 operator()(Size2_14092F100 tSize, float fScale, int nLevel) const
    {
        double fFactor = pow(0.5, nLevel + 1);
        Size3_14092F100 tResult;
        tResult[0] = static_cast<int>(static_cast<int>(static_cast<unsigned int>(roundf(tSize.x * fScale))) * fFactor);
        tResult[1] = static_cast<int>(static_cast<int>(static_cast<unsigned int>(roundf(tSize.y * fScale))) * fFactor);
        tResult[2] = 1;
        return tResult;
    }
};

// The stored callable's call slot: scales a size, rounds each side and halves it level + 1 times.
struct Callable_14092F100
{
    LevelSize_14092F100 fnCall;
    Size3_14092F100 DoCall(Size2_14092F100&& tSize, float&& fScale, int&& nLevel);
};

// 0x000000014092F100
Size3_14092F100 Callable_14092F100::DoCall(Size2_14092F100&& tSize, float&& fScale, int&& nLevel)
{
    return fnCall(std::forward<Size2_14092F100>(tSize), std::forward<float>(fScale), std::forward<int>(nLevel));
}
