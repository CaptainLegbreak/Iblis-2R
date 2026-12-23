// PLRMSG_GetPotionManaPercent (Iblis-Codex 0x00548640, Source/D2Game/PLAYER/PlrMsg.cpp): how much of the unit's mana it
// has once its mana potion has worked, in percent, 100 at most; 0 without a potion.
#include "D2Assert.h"

struct D2ItemStatCostTxt;

struct D2CharStatsTxt
{
    char _unk0x00[0x36];
    unsigned char nManaRegen;               // 0x36
};

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                        // 0x170
};

struct D2StatListStrc
{
    char _unk0x000[0x1C];
    int dwFlags;                            // 0x1C
    unsigned int dwStateNo;                 // 0x20
    float fDelay;                     // 0x24
    char _unk0x028[0x68 - 0x28];
    D2StatListStrc* pNext;                  // 0x68
    char _unk0x070[0xD0 - 0x70];
    D2StatListStrc* first;             // 0xD0
    D2StatListStrc* second;            // 0xD8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x008[0x88 - 0x08];
    D2StatListStrc* pStatListEx;            // 0x88
    char _unk0x090[0xD8 - 0x90];
    D2GameStrc* pGame;                      // 0xD8
    char _unk0x0E0[0x1BD - 0xE0];
    unsigned char nDataSet;                 // 0x1BD
};

D2ItemStatCostTxt* SKILLS_GetItemStatCostTxtRecord(unsigned char nDataSet, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same objects, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects, seen through the types this unit names
int STATLIST_GetMaxManaFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256270
// iblis: differs the same objects, seen through the types this unit names
D2CharStatsTxt* PLRMSG_GetCharStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x0000000140078690
// iblis: differs the same objects, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->pStatListEx;
    if (!pStatList)
        return 0;
    D2ItemStatCostTxt* pRecord = SKILLS_GetItemStatCostTxtRecord(pUnit->nDataSet, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pEx = pUnit->pStatListEx;
    if (pEx && pEx->dwFlags < 0 && nState)
    {
        for (D2StatListStrc* p = pEx->first; p; p = p->pNext)
        {
            if (p->dwStateNo == nState)
                return p;
        }
        for (D2StatListStrc* p = pEx->second; p; p = p->pNext)
        {
            if (p->dwStateNo == nState)
                return p;
        }
    }
    return nullptr;
}

inline int STATLIST_GetListExpireFrame(const D2StatListStrc* pStatList) { return (int)pStatList->fDelay; }

// 0x000000014033BED0
unsigned char sub_000000014033BED0(D2UnitStrc* pUnit)
{
    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
    const int nMaxMana = STATLIST_GetMaxManaFromUnit(pUnit);
    D2StatListStrc* pManaPotStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 0x6A);
    if (!pManaPotStatList || !nMaxMana)
        return 0;

    D2CharStatsTxt* pCharStatsTxtRecord = PLRMSG_GetCharStatsTxtRecord(pUnit->nDataSet, pUnit->dwClassId);
    if (!pCharStatsTxtRecord)
        return 0;

    int nManaRegen = 25 * pCharStatsTxtRecord->nManaRegen;
    if (!nManaRegen)
        nManaRegen = 7500;

    const int nQuotient = nMaxMana / nManaRegen;
    const int nManaMultiplier = nQuotient < 1 ? 1 : nQuotient;
    const int nRecoveryBonus = STATLIST_UnitGetStatValue(pUnit, 27, 0);
    int nFrameMultiplier = nManaMultiplier * (nRecoveryBonus + 100) / 100;
    nFrameMultiplier += STATLIST_UnitGetStatValue(pUnit, 26, 0);
    // non-original, no code: an empty loop, which gives the sum above its register
    for (int nOnce = 1; nOnce; --nOnce) {}
    const long long nPercent = 100 * (nMana + (long long)nFrameMultiplier * (STATLIST_GetListExpireFrame(pManaPotStatList) - pUnit->pGame->dwGameFrame)) / nMaxMana;
    if (nPercent < 0)
        return 0;
    return (unsigned char)(nPercent > 100 ? 100 : nPercent);
}
