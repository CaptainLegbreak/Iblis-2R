// iblis: std:c++17
#include <math.h>
#include <utility>

struct Size2_1409A1D40
{
    int x;
    int y;
};

struct Size3_1409A1D40
{
    int v[3];
    int& operator[](int i) { return v[i]; }
};

struct LevelSize_1409A1D40
{
    Size3_1409A1D40 operator()(Size2_1409A1D40 tSize, float fScale, int nLevel) const
    {
        double fFactor = pow(0.5, nLevel + 1);
        Size3_1409A1D40 tResult;
        tResult[0] = static_cast<int>(static_cast<int>(static_cast<unsigned int>(roundf(tSize.x * fScale))) * fFactor);
        tResult[1] = static_cast<int>(static_cast<int>(static_cast<unsigned int>(roundf(tSize.y * fScale))) * fFactor);
        tResult[2] = 1;
        return tResult;
    }
};

// The stored callable's call slot: scales a size, rounds each side and halves it level + 1 times.
struct Callable_1409A1D40
{
    LevelSize_1409A1D40 fnCall;
    Size3_1409A1D40 DoCall(Size2_1409A1D40&& tSize, float&& fScale, int&& nLevel);
};

// 0x00000001409A1D40
Size3_1409A1D40 Callable_1409A1D40::DoCall(Size2_1409A1D40&& tSize, float&& fScale, int&& nLevel)
{
    return fnCall(std::forward<Size2_1409A1D40>(tSize), std::forward<float>(fScale), std::forward<int>(nLevel));
}
