#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2MonStatsTxt
{
    char unk0x00[0xF2];
    unsigned char nDrain[3];                // 0xF2
};
struct D2DifficultyLevelsTxt
{
    char unk0x00[0x1C];
    int nLifeStealDivisor;                  // 0x1C
    char unk0x20[0x64];
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;              // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonStatsTxt;            // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;  // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct Block_140377340
{
    char aHeader[0x14];                     // 0x00
    Style_140377340 tStyle;                 // 0x14
    char aRest[0x20];                       // 0x1C
};
struct Data_140377340
{
    char unk0x00[0x30];
    unsigned char nFlags;                   // 0x30
    char unk0x31[0x47];
    Block_140377340 tBlock;                 // 0x78
};
struct Unit_140377340
{
    int nType;                              // 0x00
    char unk0x04[0xC];
    Data_140377340* pData;                  // 0x10
};
struct Defaults_140377340
{
    char unk0x00[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[0x2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The unit style of 0x0000000140377340; only the field that this function needs is set from the game.
inline Style_140377340 D2GAME_GetUnitStyle(D2GameStrc* pGame, D2UnitStrc* pUnitArg)
{
    Defaults_140377340* pDefaults = reinterpret_cast<Defaults_140377340*>(pGame);
    Unit_140377340* pUnit = reinterpret_cast<Unit_140377340*>(pUnitArg);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nSlot)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    nSlot = nSlot > 0 ? nSlot : 0;
    const int nMax = pDataTables->nDifficultyLevelsTxtRecordCount - 1;
    nSlot = nSlot < nMax ? nSlot : nMax;
    return &pDataTables->pDifficultyLevelsTxt[nSlot];
}

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline bool SUNIT_IsAlive(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwFlagEx & 0x10000)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return false;
        return true;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return false;
        return true;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
struct Unit;
int sub_0000000140460530(Unit* pUnit, int nAmount);   // 0x0000000140460530

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

// Heals a unit by a share of the damage it did, less against monsters that give little and on higher difficulties, and passes a part on to its owner.
// 0x00000001404605D0
bool sub_00000001404605D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nDamage, int nPercent, int nOwnerPercent, int nMaxDamage)
{
    if (!pUnit || !pTarget || nPercent <= 0)
        return false;
    if (pTarget->dwUnitType != 0 && pTarget->dwUnitType != 1)
        return false;
    if (!sub_0000000140379B10(pGame, pUnit, pTarget, true))
        return false;
    if (!SUNIT_IsAlive(pUnit))
        return false;
    D2UnitStrc* pOwner;
    if (pUnit->dwUnitType != 1)
        pOwner = nullptr;
    else
        pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (pOwner && !SUNIT_IsAlive(pOwner))
        return false;
    if (pTarget->dwUnitType == 1)
    {
        if (!pTarget->pMonsterData || !pTarget->pMonsterData->pMonStatsTxt)
            return false;
        const unsigned char nDrain = pTarget->pMonsterData->pMonStatsTxt->nDrain[D2GAME_GetUnitStyle(pGame, pTarget).nFirst];
        if (nDrain == 0)
            return false;
        if (nDrain != 100)
            nDamage = DATATBLS_ApplyRatio(nDamage, nDrain, 100);
    }
    nDamage = D2_Min(nDamage, nMaxDamage);
    const D2DifficultyLevelsTxt* pDifficultyLevelsTxt = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, pGame->nSlot);
    if (pDifficultyLevelsTxt->nLifeStealDivisor)
        nDamage /= pDifficultyLevelsTxt->nLifeStealDivisor;
    int nHeal = DATATBLS_ApplyRatio(nDamage, nPercent, 100);
    if (nHeal <= 0)
        return false;
    if (pOwner && nOwnerPercent > 0)
        nHeal -= sub_0000000140460530(reinterpret_cast<Unit*>(pOwner), DATATBLS_ApplyRatio(nHeal, nOwnerPercent, 100));
    nHeal -= sub_0000000140460530(reinterpret_cast<Unit*>(pUnit), nHeal);
    if (pOwner && nHeal > 0)
        sub_0000000140460530(reinterpret_cast<Unit*>(pOwner), nHeal);
    UNITS_SetOverlay(pUnit, 151);
    if (nOwnerPercent > 0 && pOwner)
        UNITS_SetOverlay(pOwner, 151);
    return true;
}
