// iblis: std:c++17
#include <math.h>
#include <utility>

struct Size2_14098F1F0
{
    int x;
    int y;
};

struct Vector3_14098F1F0
{
    int v[3];
    Vector3_14098F1F0(int nX, int nY, int nZ)
    {
        v[0] = nX;
        v[1] = nY;
        v[2] = nZ;
    }
};

struct Extent3_14098F1F0
{
    int nWidth;
    int nHeight;
    int nDepth;
    Extent3_14098F1F0(const Vector3_14098F1F0& t) : nWidth(t.v[0]), nHeight(t.v[1]), nDepth(t.v[2]) {}
};

struct Function_14098F1F0
{
    Vector3_14098F1F0 operator()(Size2_14098F1F0 tSize, float fScale) const
    {
        int nX = static_cast<int>(static_cast<unsigned int>(roundf(tSize.x * fScale))) / 2;
        int nY = static_cast<int>(static_cast<unsigned int>(roundf(tSize.y * fScale))) / 2;
        return Vector3_14098F1F0(nX, nY, 1);
    }
};

// The stored callable's call slot: scales a size, rounds each side and halves it.
struct Callable_14098F1F0
{
    Function_14098F1F0 fnCall;
    Extent3_14098F1F0 DoCall(Size2_14098F1F0&& tSize, float&& fScale);
};

// 0x000000014098F1F0
Extent3_14098F1F0 Callable_14098F1F0::DoCall(Size2_14098F1F0&& tSize, float&& fScale)
{
    return fnCall(std::forward<Size2_14098F1F0>(tSize), std::forward<float>(fScale));
}
