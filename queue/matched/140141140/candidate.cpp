#include "D2Assert.h"

struct Entry_0000000140141140
{
    unsigned int nValue;                    // 0x00
    unsigned int nUnused;                   // 0x04
};

extern Entry_0000000140141140 g_00000001419E72B4[];   // 0x00000001419E72B4

struct Object_0000000140141140
{
    char unk0x00[0x68];
    short nDivisor;                         // 0x68
};

// 0x0000000140141140
unsigned int sub_0000000140141140(Object_0000000140141140* pObject, int nIndex)
{
    nIndex &= 0xF;
    D2_ASSERT(nIndex < 14);
    D2_ASSERT(pObject);
    int nDivisor = pObject->nDivisor;
    if (!nDivisor)
        nDivisor = 1;
    return ((g_00000001419E72B4[nIndex].nValue << 8) + 128) / nDivisor;
}
