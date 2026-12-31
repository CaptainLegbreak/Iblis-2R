#include "D2Assert.h"

struct D2MonsterDataStrc
{
    char unk0x00[0x20];
    unsigned char nUMods[9];                // 0x20
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2MonUModTxt
{
    char unk0x00[7];
    unsigned char bTransfer;                // 0x07
    char unk0x08[0x18];
};
struct D2DataTablesStrc
{
    char unk0x00[0x1448];
    D2MonUModTxt* pMonUModTxt;              // 0x1448
    unsigned long long nMonUModTxtRecordCount;   // 0x1450
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->nUMods;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline int MONSTERUNIQUE_CountUMods(const unsigned char* pUMods)
{
    for (int i = 0; i < 9; ++i)
    {
        if (!*pUMods)
            return i;
        ++pUMods;
    }
    return 9;

}

inline D2MonUModTxt* DATATBLS_GetMonUModTxtRecord(unsigned char nVersion, int nUMod)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (nUMod < pTables->nMonUModTxtRecordCount)
        return &pTables->pMonUModTxt[nUMod];
    return nullptr;
}

// Adds the modifiers of one monster that may be handed on to those another already has, up to nine.
// 0x00000001403D79D0
void sub_00000001403D79D0(D2UnitStrc* pSource, D2UnitStrc* pTarget, bool bUnused, bool bAll)
{
    const unsigned char* pSourceMods = MONSTERS_GetUMods(pSource);
    unsigned char* pTargetMods = MONSTERS_GetUMods(pTarget);
    if (!pSourceMods || !pTargetMods)
        return;
    int nMod = MONSTERUNIQUE_CountUMods(pTargetMods);
    pTargetMods += nMod;
    for (; nMod < 9; ++nMod)
    {
        const unsigned char nUMod = *pSourceMods;
        if (!nUMod)
            return;
        D2MonUModTxt* pRecord = DATATBLS_GetMonUModTxtRecord(UNITS_GetItemsTxtVersion(pSource), nUMod);
        if (!pRecord)
            return;
        if (pRecord->bTransfer && (bAll || nUMod != 30))
            *pTargetMods++ = nUMod;
        ++pSourceMods;
    }
}
