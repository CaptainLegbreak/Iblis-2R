#include "D2Assert.h"

struct Seed_140172700
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

// Only the fields this function reads.
struct Unit
{
    int nType;                              // 0x00
    int nClass;                             // 0x04
    char pad08[0x20];
    Seed_140172700 tSeed;                   // 0x28
};

extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10

// A bit array of flags, one bit per 16 entries of the indexed table.
struct BitArray_140172700
{
    unsigned char* pBits;                   // 0x00
};
extern BitArray_140172700* g_0000000141EDAF78;   // 0x0000000141EDAF78

struct Settings_140172700
{
    char pad00[0x19];
    unsigned char nFlags;                   // 0x19
};
extern Settings_140172700** g_0000000141EDAF80;   // 0x0000000141EDAF80

struct Choice_140172700
{
    unsigned short nId;                     // 0x00
    bool bChecked;                          // 0x02
    char pad03;
    int nRequiredBit;                       // 0x04
    int nBitIndex;                          // 0x08
    int nClass;                             // 0x0C
};
extern Choice_140172700 g_00000001419EAC40[];   // 0x00000001419EAC40

struct Picker_140172700
{
    char pad00[0x8];
    Choice_140172700* pChoices;             // 0x08
    int nCount;                             // 0x10
    int nPicked;                            // 0x14
};

inline unsigned int SEED_RollRandomNumber(Seed_140172700* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_140172700* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nRoll = SEED_RollRandomNumber(pSeed);
    if ((nMax & (nMax - 1)) == 0)
        return nRoll & (nMax - 1);
    return nRoll % static_cast<unsigned int>(nMax);
}

inline int BitArray_Test(BitArray_140172700* pArray, int nBit)
{
    return (pArray->pBits[nBit >> 3] >> (nBit & 7)) & 1;
}

// Picks a random choice for the local player, up to 10 tries: the first two are always fine; a later one must suit
// the player's class (or class 8) and either be unchecked or have its flag bit as required. Falls back to 2.
// 0x0000000140172700
void sub_0000000140172700(Picker_140172700* pPicker)
{
    int nTries = 10;
    Unit* pPlayer = sub_0000000140073B10(g_0000000141EBE5EC);
    D2_ASSERT(pPlayer);
    int nClass = pPlayer->nClass;
    do
    {
        --nTries;
        pPicker->nPicked = SEED_RollLimitedRandomNumber(&pPlayer->tSeed, pPicker->nCount);
        if (pPicker->nPicked < 2)
            continue;
        Choice_140172700* pChoice = &pPicker->pChoices[pPicker->nPicked];
        if (pChoice->nClass != nClass && pChoice->nClass != 8)
            continue;
        if (!pChoice->bChecked)
            return;
        D2_ASSERT(g_0000000141EDAF78);
        if (BitArray_Test(g_0000000141EDAF78, pChoice->nBitIndex << 4) != pChoice->nRequiredBit)
            continue;
        if (pPicker->pChoices != g_00000001419EAC40 || pPicker->pChoices[pPicker->nPicked].nId != 0xFF)
            return;
        D2_ASSERT(g_0000000141EDAF80);
        if (!((*g_0000000141EDAF80)->nFlags & 0x20))
            return;
        break;
    } while (nTries);
    pPicker->nPicked = 2;
}
