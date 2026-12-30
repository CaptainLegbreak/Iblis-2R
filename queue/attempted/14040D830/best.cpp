#include "D2Assert.h"
#include <string.h>

typedef unsigned char uint8_t;
struct Record_1401B7560;
struct Object_1401B5340;
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x88 - 0x08];
    StatList* stats;                        // 0x088
    char unk0x090[0x124 - 0x90];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct D2SkillsTxt
{
    char unk0x000[0x24];
    unsigned char nFlags24;                 // 0x024: bit 0 and bit 1 pick how the missiles are sent out
    char unk0x025[0x68 - 0x25];
    short nSrvMissile;                      // 0x068
    char unk0x06A[0x1A0 - 0x6A];
    int nCalcCount;                         // 0x1A0
    int nCalcDamage;                        // 0x1A4
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// A callback with room for 0x200 bytes; word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Callback_14040D830
{
    unsigned long long nWord;               // 0x000
    char aStorage[0x200];                   // 0x008

    __forceinline Callback_14040D830()
    {
        memset(aStorage, 0, sizeof(aStorage));
        nWord = 1;
    }
    Callback_14040D830(const Callback_14040D830& tOther);
    ~Callback_14040D830();
};

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
int sub_000000014028F730(D2UnitStrc* pUnit);   // 0x000000014028F730
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E7C0
void* Weapon(void* pObject);   // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
bool sub_000000014040CFF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel, int nCount, int nDamage, int nMissile, bool bA, bool bB, bool bC, Callback_14040D830 tCallback);   // 0x000000014040CFF0
bool sub_000000014040D4E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel, int nHits, int nPercent);   // 0x000000014040D4E0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline void UNITS_SetFlag40(D2UnitStrc* pUnit, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= 0x40;
    else
        pUnit->dwFlagEx &= ~0x40u;
}
inline int GetStat_14040D830(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
inline int GetWeaponClass_14040D830(D2UnitStrc* pUnit)
{
    D2UnitStrc* pWeapon = static_cast<D2UnitStrc*>(Weapon(pUnit));
    if (!pWeapon)
        return 0;
    return sub_000000014022D2B0(pWeapon->nItemsTxtVersion, pWeapon->dwClassId);
}
// The missile an attack with a bow or crossbow sends out; a magic arrow's level comes back in *pLevel.
inline int GetRangedMissile_14040D830(D2UnitStrc* pUnit, int* pLevel)
{
    if (!pUnit)
        return 0;
    if (UNITS_GetUnitType(pUnit))
    {
        int nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 157, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 27;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 158, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 41;
        }
        return 0;
    }
    const int nClass = GetWeaponClass_14040D830(pUnit);
    if (nClass == 1)
    {
        int nLevel = GetStat_14040D830(pUnit, 157, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 27;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 158, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 41;
        }
        return 0;
    }
    else if (nClass == 7)
    {
        int nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 157, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 27;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 158, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 41;
        }
        return 31;
    }
    return -1;
}
inline bool IsPlainMissile_14040D830(int nMissile)
{
    if (nMissile == 27)
        return false;
    return true;
}

// An attack that strikes several times: with the skill's own missile, the bow's missile, or in melee.
// 0x000000014040D830
int sub_000000014040D830(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pGame->nItemFormat, nSkillId));
    if (!pSkillsTxt)
        return 0;
    UNITS_SetFlag40(pUnit, 1);
    const int nCount = sub_000000014028D240(pGame->nItemFormat, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalcCount, nSkillId, nSkillLevel);
    if (nCount <= 0)
        return 0;
    const int nDamage = sub_000000014028D240(pGame->nItemFormat, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalcDamage, nSkillId, nSkillLevel);
    // The callee's tenth argument is dropped by the original's link; the Debug build passes true.
    if (pSkillsTxt->nSrvMissile > -1 && pSkillsTxt->nSrvMissile < DATATBLS_GetDataTables(pGame->nItemFormat)->nMissilesTxtRecordCount)
    {
        const int nMissile = pSkillsTxt->nSrvMissile;
        const bool bFirst = (pSkillsTxt->nFlags24 & 2) != 0;
        const bool bSecond = (pSkillsTxt->nFlags24 & 1) != 0;
        return sub_000000014040CFF0(pGame, pUnit, pSkillsTxt, nSkillId, nSkillLevel, nCount, nDamage, nMissile, bFirst, true, bSecond, Callback_14040D830());
    }
    if (sub_000000014028F730(pUnit))
    {
        const int nMissile = GetRangedMissile_14040D830(pUnit, &nSkillLevel);
        const bool bPlain = IsPlainMissile_14040D830(nMissile);
        return sub_000000014040CFF0(pGame, pUnit, pSkillsTxt, nSkillId, nSkillLevel, nCount, nDamage, nMissile, false, true, bPlain, Callback_14040D830());
    }
    return sub_000000014040D4E0(pGame, pUnit, pSkillsTxt, nSkillId, nSkillLevel, nCount, nDamage);
}
