#include "D2Assert.h"

struct Item_1400D7F30
{
    short nKind;                            // 0x00
};

// A candidate in the unit's list.
struct Holder_14018CDE0
{
    Item_1400D7F30* pItem;                  // 0x00
    Holder_14018CDE0* pNext;                // 0x08
    char pad10[0x38 - 0x10];
    int nPriority;                          // 0x38
    char pad3C[0x44 - 0x3C];
    int nSlot;                              // 0x44
    char pad48[0x4C - 0x48];
    int nBusy;                              // 0x4C
};

struct Target_1400D7F30
{
    char pad00[0x27];
    unsigned char nFlags;                   // 0x27
};

struct Node_1400D7F30
{
    Target_1400D7F30* pTarget;              // 0x00
};

struct Unit
{
    char pad000[0x100];
    Holder_14018CDE0** ppHolders;           // 0x100
};

struct Sound_1400D7F30
{
    unsigned short nSound;                  // 0x00
    unsigned short nUnused;                 // 0x02
};

Unit* sub_000000014006B290(int nId); // 0x000000014006B290
int sub_000000014018CDE0(int* pState, Holder_14018CDE0* pHolder);   // 0x000000014018CDE0
void sub_000000014011E210(int* pUnit, int nValue); // 0x000000014011E210
extern int g_0000000141DD2314;   // 0x0000000141DD2314
extern const Sound_1400D7F30 g_00000001415698E8[10];   // 0x00000001415698E8

// For the player unit: classifies the chosen holder (stored in *pMode), may swap in the unit's best idle holder for
// targets flagged 0x10, and plays the mode's sound; true for modes 0 and 5 and for other units.
// 0x00000001400D7F30
int sub_00000001400D7F30(Unit* pUnit, Holder_14018CDE0** ppHolder, int* pMode)
{
    if (pUnit != sub_000000014006B290(g_0000000141DD2314))
        return 1;
    if (!ppHolder || !*ppHolder)
        return 0;
    unsigned int nMode = sub_000000014018CDE0((int*)pUnit, *ppHolder);
    if (pMode)
        *pMode = nMode;
    Node_1400D7F30* pNode = (Node_1400D7F30*)*ppHolder;
    if (!pNode || !pNode->pTarget)
        return 0;
    bool bSwap = false;
    switch (nMode)
    {
    case 1:
    case 2:
    case 4:
        bSwap = (pNode->pTarget->nFlags & 0x10) != 0;
        break;
    }
    if (bSwap)
    {
        D2_ASSERT(pUnit);
        Holder_14018CDE0* pBest = nullptr;
        if (pUnit->ppHolders)
        {
            for (Holder_14018CDE0* p = *pUnit->ppHolders; p; p = p->pNext)
            {
                if (p->pItem->nKind == 0 && p->nBusy == 0)
                {
                    if (!pBest)
                        pBest = p;
                    else if (p->nSlot == -1)
                        pBest = p;
                    else if (pBest->nSlot != -1 && p->nPriority > pBest->nPriority)
                        pBest = p;
                }
            }
        }
        *ppHolder = pBest;
        nMode = sub_000000014018CDE0((int*)pUnit, pBest);
    }
    if (nMode == 5 || nMode == 0)
        return 1;
    D2_ASSERT(nMode < 10);
    const Sound_1400D7F30& tSound = g_00000001415698E8[nMode];
    if (tSound.nSound)
        sub_000000014011E210((int*)pUnit, tSound.nSound);
    return 0;
}
