#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2InventoryStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x80];
    StatList* stats;                  // 0x088
    char unk0x90[0x98];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_14025BCE0
{
    char unk0x00[0xC8];
    int nType;                  // 0xC8
};
struct D2AnimDataRecordStrc
{
    char szAnimDataName[8];                 // 0x00
    unsigned int dwFrames;                  // 0x08
    int dwAnimSpeed;                        // 0x0C
    unsigned char pFrameFlags[144];         // 0x10
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_00000001402D6380(D2UnitStrc* pUnit, int nClassId, int nMode, int nUnitType, void* pInventory, void* pPath, long long nPathSize, void* pWeaponClass, int nTransformationState, int bNoWeapon, unsigned char nVersion);   // 0x00000001402D6380
// iblis: differs the seventh argument is the size of the path buffer, a number
D2AnimDataRecordStrc* sub_00000001402ECC50(unsigned char nVersion, const char* szPath);   // 0x00000001402ECC50
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254600
int sub_000000014029D900(D2UnitStrc* pUnit, unsigned int nItemType);   // 0x000000014029D900
// iblis: differs only the low half of the result is tested here, so it is taken as a number

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned char UNITS_GetItemsTxtVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline int ITEMS_GetWeaponClassCode(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    if (!pItemsTxt)
        return 0;
    return pItemsTxt->nType;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    int nValue = 0;
    if (pUnit && pUnit->stats)
    {
        StatList* pStatList = pUnit->stats;
        StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
        if (pRecord)
            nValue = sub_0000000140250F10(pStatList, nStat << 16 | nLayer, pRecord);
    }
    return nValue;
}

inline int DATATBLS_ApplyDiminishingReturns(int nValue)
{
    if (nValue == 0)
        return 0;
    return 120 * nValue / (nValue + 120);
}

inline bool UNITS_IsTwoHanding(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0 && sub_000000014029D900(pUnit, 39) && (pUnit->secondaryFlags & 8);
}

inline void* UNITS_GetInventory(D2UnitStrc* pUnit)
{
    return sub_000000014027D6D0(pUnit);
}

// How many frames pass until a unit's attack with a weapon lands, by the animation and the unit's attack speed.
// 0x0000000140471860
int sub_0000000140471860(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    int nActionFrame = 10;
    char szPath[8];
    int dwWeaponClass = ITEMS_GetWeaponClassCode(pItem);
    const int bNoWeapon = pItem == nullptr;
    sub_00000001402D6380(pUnit, UNITS_GetClassId(pUnit), 7, UNITS_GetUnitType(pUnit), UNITS_GetInventory(pUnit), szPath, 8, &dwWeaponClass, 0, bNoWeapon, !pUnit ? (unsigned char)0 : pUnit->nItemsTxtVersion);
    const unsigned char nVersion = UNITS_GetItemsTxtVersion(pUnit);
    D2AnimDataRecordStrc* pRecord = sub_00000001402ECC50(nVersion, szPath);
    if (pRecord)
    {
        const int nSpeed = pRecord->dwAnimSpeed;
        unsigned int nFrame = 0;
        while (nFrame < pRecord->dwFrames && nFrame < 144 && !pRecord->pFrameFlags[nFrame])
            ++nFrame;
        int nAttackRate = STATLIST_UnitGetStatValue(pUnit, 68, 0);
        int nItemRate = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 93, 0);
        if (nItemRate)
            nItemRate = 120 * nItemRate / (nItemRate + 120);
        nAttackRate += nItemRate;
        const int nMaxRate = UNITS_IsTwoHanding(pUnit) ? 250 : 175;
        if (nAttackRate < 15)
            nAttackRate = 15;
        else if (nAttackRate > nMaxRate)
            nAttackRate = nMaxRate;
        nActionFrame = static_cast<int>(nFrame << 8) / (nSpeed * nAttackRate / 100);
    }
    else
    {
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    }
    return nActionFrame;
}
