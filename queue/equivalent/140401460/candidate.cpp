// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MissileDataStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwOwnerFlags;                       // 0x1C
    char unk0x20[0xB10];
    unsigned int StatFlags[7];              // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x8];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[0x58];
    D2StatListStrc* pStatList;              // 0x088
    char unk0x90[0x58];
    int dwOwnerType;                        // 0x0E8
    int dwOwnerId;                          // 0x0EC
    char unk0xF0[0x38];
    unsigned int dwFlagEx2;                 // 0x128
    int nCastId;                            // 0x12C
    char unk0x130[0x8D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2MissilesTxt
{
    char unk0x00[0x24];
    unsigned char nMissileFlags[4];         // 0x24
    char unk0x28[0x90];
    unsigned char nHitClass;                // 0xB8
    char unk0xB9[0x1D];
    unsigned char nKnockBack;               // 0xD6
};
D2MissilesTxt* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2ItemStatCostTxt;
D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStatId, D2ItemStatCostTxt* pTxtRecord);   // 0x0000000140250F10

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    char unk0x06[0x12];
    int nTickCount;                         // 0x18
    char unk0x1C[0x11C];
    int unk0x138;                           // 0x138
    char unk0x13C[0x08];
    unsigned int nHitClass;                 // 0x144
    bool bHitClassSet;                      // 0x148
};
unsigned int sub_000000014039C790(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, int bPhysical);   // 0x000000014039C790
void sub_000000014042E600(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014042E600
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void sub_00000001403B6990(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pAttacker, const D2DamageStrc* pDamage, int nStat);   // 0x00000001403B6990
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->dwFlagEx2 & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerId);
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount && pUnit->pStatList && pUnit->pStatList->dwOwnerFlags < 0 && (pUnit->pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))))
        return 1;
    return 0;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int MISSILE_GetHitClass(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return 0;
    const D2MissilesTxt* pMissilesTxtRecord = sub_00000001400DD730(pMissile->nItemsTxtVersion, pMissile->dwClassId);
    if (!pMissilesTxtRecord)
        return 0;
    return pMissilesTxtRecord->nHitClass;
}

inline unsigned int MISSILE_GetFlags(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return pMissile->pMissileData->dwFlags;
    return 0;
}

inline void MISSMODE_SetMissileHitFlags(D2UnitStrc* pMissile, D2DamageStrc* pDamage)
{
    if (MISSILE_GetFlags(pMissile) & 1)
        pDamage->dwHitFlags |= 0x20;
    if (MISSILE_GetFlags(pMissile) & 2)
        pDamage->dwHitFlags |= 0x80;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    D2ItemStatCostTxt* pTxtRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStatId);
    if (!pTxtRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStatId << 16, pTxtRecord);
}

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->nCastId;
}

inline void UNITS_SetCastId(D2UnitStrc* pUnit, int nCastId)
{
    if (pUnit)
        pUnit->nCastId = nCastId;
}

inline int MISSILE_IsStopped(const D2MissilesTxt* pMissilesTxtRecord)
{
    return !(pMissilesTxtRecord->nMissileFlags[0] & 0x40) && !pMissilesTxtRecord->nKnockBack;
}

// Sets a missile hit's result flags (hit, knockback, block and dodge), its hit class and critical damage, then runs the
// hit as the owner with the missile's cast id.
// 0x0000000140401460
void MISSMODE_SetDamageFlags(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pDefender, D2DamageStrc* pDamage)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return;
    const D2MissilesTxt* pMissilesTxtRecord = sub_00000001400DD730(pGame->nItemsTxtVersion, pMissile->dwClassId);
    if (!pMissilesTxtRecord)
        return;
    pDamage->wResultFlags |= 1;
    if (!STATES_CheckState(pDefender, 54))
    {
        if (pMissilesTxtRecord->nMissileFlags[0] & 0x40)
            pDamage->wResultFlags |= 4;
        else if (pMissilesTxtRecord->nMissileFlags[0] & 0x80)
            pDamage->wResultFlags |= 0x4000;
        if (pMissilesTxtRecord->nKnockBack > 0 && static_cast<int>(SEED_RollRandomNumber(&pMissile->tSeed) % 100) < pMissilesTxtRecord->nKnockBack)
            pDamage->wResultFlags |= 8;
    }
    unsigned int nBlockFlags = sub_000000014039C790(pGame, nullptr, pDefender, 1, pDamage->nTickCount != 0);
    if ((nBlockFlags & 0x1F) && MISSILE_IsStopped(pMissilesTxtRecord))
    {
        pDamage->wResultFlags &= static_cast<unsigned short>(~1);
        pDamage->wResultFlags |= 0x4000;
        nBlockFlags &= 0xFFFFFFE0;
    }
    if (nBlockFlags & 8)
        pDamage->wResultFlags |= 0x200;
    if (nBlockFlags & 2)
        pDamage->wResultFlags |= 0x100;
    if (nBlockFlags & 0x11)
        pDamage->wResultFlags |= 0x10;
    if (nBlockFlags)
        pDamage->wResultFlags &= static_cast<unsigned short>(~1);
    pDamage->nHitClass = (pDamage->nHitClass & 0xF0) | MISSILE_GetHitClass(pMissile);
    if (pDamage->nHitClass & 0xF0)
        pDamage->bHitClassSet = true;
    sub_000000014042E600(pOwner, pDefender, pDamage);
    MISSMODE_SetMissileHitFlags(pMissile, pDamage);
    pDamage->unk0x138 = STATLIST_UnitGetStatValue(pMissile, 0x147);
    const int nPreviousCastId = UNITS_GetCastId(pOwner);
    UNITS_SetCastId(pOwner, UNITS_GetCastId(pMissile));
    if (pDamage->wResultFlags & 1)
    {
        SUNITDMG_ExecuteEvents(pGame, pOwner, pDefender, 1, pDamage);
        sub_00000001403B6990(pGame, pOwner, pDefender, pDamage, 208);
    }
    SUNITDMG_ExecuteMissileDamage(pGame, pOwner, pDefender, pDamage);
    UNITS_SetCastId(pOwner, nPreviousCastId);
}
