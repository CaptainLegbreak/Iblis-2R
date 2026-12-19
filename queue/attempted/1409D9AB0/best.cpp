#include <stdlib.h>

struct Vec2i_1409D9AB0
{
    int x, y;
};

// The index of the highest set bit (0 for 0 or 1), by halving.
inline int HighBit_1409D9AB0(unsigned int nValue)
{
    int nBit = 0;
    if (nValue & 0xFFFF0000)
    {
        nValue >>= 16;
        nBit = 16;
    }
    if (nValue & 0xFF00)
    {
        nValue >>= 8;
        nBit += 8;
    }
    if (nValue & 0xF0)
    {
        nValue >>= 4;
        nBit += 4;
    }
    if (nValue & 0xC)
    {
        nValue >>= 2;
        nBit += 2;
    }
    if (nValue & 2)
        nBit += 1;
    return nBit;
}

// Scales the vector by a power of two so its larger component has its top bit at bit 29; returns the shift applied
// (negative when it shifted right).
// 0x00000001409D9AB0
int sub_00000001409D9AB0(Vec2i_1409D9AB0* pVector)
{
    int x = pVector->x;
    int y = pVector->y;
    int nBit = HighBit_1409D9AB0(abs(y) | abs(x));
    if (nBit <= 29)
    {
        int nShift = 29 - nBit;
        pVector->x = x << nShift;
        pVector->y = y << nShift;
        return nShift;
    }
    nBit -= 29;
    pVector->x = x >> nBit;
    pVector->y = y >> nBit;
    return -nBit;
}
