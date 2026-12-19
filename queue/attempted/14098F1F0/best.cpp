#include <math.h>

struct Size_14098F1F0
{
    int v[2];
};
struct Half_14098F1F0
{
    int nX;
    int nY;
    int nCount;
};
struct Owner_14098F1F0
{
    Half_14098F1F0 Scale(const Size_14098F1F0& size, const float& fScale);
};

// Scales a size, rounds each side and halves it.
// 0x000000014098F1F0
Half_14098F1F0 Owner_14098F1F0::Scale(const Size_14098F1F0& size, const float& fScale)
{
    Size_14098F1F0 s = size;
    const int nX = static_cast<int>(roundf(static_cast<float>(s.v[0]) * fScale)) / 2;
    const int nY = static_cast<int>(roundf(static_cast<float>(s.v[1]) * fScale)) / 2;
    return Half_14098F1F0{ nX, nY, 1 };
}
