// Gives a new player its class's starting stats (attributes, life, mana and stamina from charstats, level 1 and the
// experience for it, 100 percent movement), then raises it to the starting level of an act when a later act is given.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct UnitRecord
{
    char aData[0x30];
    unsigned char nStr;                     // 0x30
    unsigned char nDex;                     // 0x31
    unsigned char nInt;                     // 0x32
    unsigned char nVit;                     // 0x33
    unsigned char nStamina;                 // 0x34
    unsigned char nLifeAdd;                 // 0x35
    char aRest[0xD4 - 0x36];
};
struct D2DataTablesStrc
{
    char unk0x00[0x108];
    int actCount;                  // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern const int g_000000014164C598[5];   // 0x000000014164C598

UnitRecord* sub_0000000140078690(uint8_t nVersion, int nId);   // 0x0000000140078690
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
unsigned int sub_0000000140241190(unsigned char version, int cls, int level);   // 0x0000000140241190
void SUNITDMG_SetExperienceForTargetLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTargetLevel);   // 0x000000014039DC30

// The helpers defined inline have no call here: the link inlined them.
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline unsigned char DATATBLS_ClampAct(unsigned char nVersion, unsigned char nAct)
{
    const int nCount = DATATBLS_GetDataTables(nVersion)->actCount;
    if (nAct >= nCount)
        nAct = nCount - 1;
    return nAct;
}
__forceinline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

// 0x00000001403AB7C0
void sub_00000001403AB7C0(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char nAct)
{
    nAct = DATATBLS_ClampAct(pGame->nItemsTxtVersion, nAct);
    // The class id for the experience lookup below starts at -1 and is read again from the unit there.
    int nClassId = -1;
    UnitRecord* pRecord = sub_0000000140078690(pGame->nItemsTxtVersion, UNITS_GetClassId(pPlayer));
    if (!pRecord)
        return;

    STATLIST_SetUnitStat(pPlayer, 0, pRecord->nStr, 0);
    STATLIST_SetUnitStat(pPlayer, 1, pRecord->nInt, 0);
    STATLIST_SetUnitStat(pPlayer, 2, pRecord->nDex, 0);
    STATLIST_SetUnitStat(pPlayer, 3, pRecord->nVit, 0);
    STATLIST_SetUnitStat(pPlayer, 0x13, 0, 0);
    STATLIST_SetUnitStat(pPlayer, 0x14, 0, 0);
    const int nLife = (pRecord->nVit + pRecord->nLifeAdd) << 8;
    STATLIST_SetUnitStat(pPlayer, 6, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, 7, nLife, 0);
    const int nMana = pRecord->nInt << 8;
    STATLIST_SetUnitStat(pPlayer, 8, nMana, 0);
    STATLIST_SetUnitStat(pPlayer, 9, nMana, 0);
    const int nStamina = pRecord->nStamina << 8;
    STATLIST_SetUnitStat(pPlayer, 0xA, nStamina, 0);
    STATLIST_SetUnitStat(pPlayer, 0xB, nStamina, 0);
    STATLIST_SetUnitStat(pPlayer, 0xC, 1, 0);
    if (pPlayer)
        nClassId = pPlayer->dwClassId;
    STATLIST_SetUnitStat(pPlayer, 0x1E, sub_0000000140241190(pGame->nItemsTxtVersion, nClassId, 1), 0);
    STATLIST_SetUnitStat(pPlayer, 0x44, 100, 0);
    STATLIST_SetUnitStat(pPlayer, 0x43, 100, 0);
    STATLIST_SetUnitStat(pPlayer, 0x45, 100, 0);

    if (nAct)
    {
        nAct = DATATBLS_ClampAct(pGame->nItemsTxtVersion, nAct);
        const unsigned char nIndex = nAct >= 5 ? 0 : nAct;
        SUNITDMG_SetExperienceForTargetLevel(pGame, pPlayer, g_000000014164C598[nIndex]);
    }
}
