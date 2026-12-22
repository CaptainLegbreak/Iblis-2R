#include "D2Assert.h"

struct Item_1400EF850
{
    short nKind;                            // 0x00
};

// A candidate in the unit's list.
struct Holder_1401CF250
{
    Item_1400EF850* pItem;                  // 0x00
    Holder_1401CF250* pNext;                // 0x08
    char pad10[0x38 - 0x10];
    int nPriority;                          // 0x38
    char pad3C[0x44 - 0x3C];
    int nSlot;                              // 0x44
    char pad48[0x4C - 0x48];
    int nBusy;                              // 0x4C
};

struct Target_1400EF850
{
    char pad00[0x27];
    unsigned char nFlags;                   // 0x27
};

struct Node_1400EF850
{
    Target_1400EF850* pTarget;              // 0x00
};

struct Unit
{
    char pad000[0x100];
    Holder_1401CF250** ppHolders;           // 0x100
};

struct Sound_1400EF850
{
    unsigned short nSound;                  // 0x00
    unsigned short nUnused;                 // 0x02
};

Unit* sub_0000000140073B10(int nId); // 0x0000000140073B10
int sub_00000001401CF250(int* pState, Holder_1401CF250* pHolder);   // 0x00000001401CF250
void sub_0000000140143630(int* pUnit, int nValue); // 0x0000000140143630
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
extern const Sound_1400EF850 g_00000001416077F8[10];   // 0x00000001416077F8

// For the player unit: classifies the chosen holder (stored in *pMode), may swap in the unit's best idle holder for
// targets flagged 0x10, and plays the mode's sound; true for modes 0 and 5 and for other units.
// 0x00000001400EF850
int sub_00000001400EF850(Unit* pUnit, Holder_1401CF250** ppHolder, int* pMode)
{
    if (pUnit != sub_0000000140073B10(g_0000000141EBE5EC))
        return 1;
    if (!ppHolder || !*ppHolder)
        return 0;
    unsigned int nMode = sub_00000001401CF250((int*)pUnit, *ppHolder);
    if (pMode)
        *pMode = nMode;
    Node_1400EF850* pNode = (Node_1400EF850*)*ppHolder;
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
        Holder_1401CF250* pBest = nullptr;
        if (pUnit->ppHolders)
        {
            for (Holder_1401CF250* p = *pUnit->ppHolders; p; p = p->pNext)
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
        nMode = sub_00000001401CF250((int*)pUnit, pBest);
    }
    if (nMode == 5 || nMode == 0)
        return 1;
    D2_ASSERT(nMode < 10);
    const Sound_1400EF850& tSound = g_00000001416077F8[nMode];
    if (tSound.nSound)
        sub_0000000140143630((int*)pUnit, tSound.nSound);
    return 0;
}
