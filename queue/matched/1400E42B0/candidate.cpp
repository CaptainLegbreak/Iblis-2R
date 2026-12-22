#include "D2Assert.h"

struct List_1400E42B0
{
    char aUnk00[0x1C];
    unsigned int nCapacity;             // 0x1C
};

struct Owner_1400E42B0
{
    char aUnk00[0xA8];
    List_1400E42B0* pList;              // 0xA8
};

struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
List_1400E42B0* sub_0000000140097E80(Owner_1400E42B0* pOwner, int nKind, unsigned int nCount, char nArg3, char nFirst, char nSecond, char nThird);   // 0x0000000140097E80
// The original leaves r9 as this function's incoming fourth parameter for the callee's fourth argument; passing nSecond reproduces that.

// Sets the owner's list to hold nSize/2 entries (at most 0x12): size 0 frees the list, otherwise it is created on demand.
// 0x00000001400E42B0
void sub_00000001400E42B0(Owner_1400E42B0* pOwner, unsigned short nSize, char nFirst, char nSecond, char nThird)
{
    D2_ASSERT(pOwner);
    List_1400E42B0* pList = pOwner->pList;
    if (nSize == 0)
    {
        if (pList)
        {
            sub_0000000140098090((Light_140097E80*)pList);
            pOwner->pList = nullptr;
        }
        return;
    }
    unsigned int nCount = nSize >> 1;
    if (!pList)
    {
        pList = sub_0000000140097E80(pOwner, 2, nCount, nSecond, nFirst, nSecond, nThird);
        pOwner->pList = pList;
        if (!pList)
            return;
    }
    if (nCount)
        pList->nCapacity = (nCount < 0x12 ? nCount : 0x12) << 3;
}
