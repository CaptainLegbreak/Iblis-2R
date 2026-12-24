// Server skill function: corpse explosion.
#include <new>
#include "D2Assert.h"

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
    DamageCallbackStorage callback;         // 0x158
};

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x101];
    unsigned char nGameType;                // 0x101
    char unk0x102[2];
    unsigned char nSlot;              // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107;
    int nValue108;                          // 0x108
};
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
    char aRest[0x38 - 0x1C];                // 0x1C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    unsigned char nFlags;                   // 0x30
    char unk0x31[0x47];
    Block_140377340 tBlock;                 // 0x78
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[8];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x98];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nDataSet;                 // 0x1BD
};
struct Record_1401B7560
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x070
    char unk0x74[0x10];
    int auraRange;                    // 0x084
    char unk0x88[0xFE];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    char unk0x18C[4];
    int dwCalc[4];                          // 0x190
    char unk0x1A0[0xE4];
    unsigned char nElement;                   // 0x284
};
struct Record_1401B75D0
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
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
struct D2ActiveRoomStrc;
struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
// What a monster's stats start with.
struct MonStatsInit
{
    int nMinHP;                             // 0x00
    int nMaxHP;                             // 0x04
    int aRest[12];                          // 0x08
};
// What the area search hands to 0x000000014045D8B0.
struct D2CorpseExplosionArgsStrc
{
    D2DamageStrc* pDamage;                  // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nFullRangeSq;                       // 0x10
};
struct StatList;
struct StatRecord;
struct Object_1402019A0;
struct Game;
struct Skill;
struct D2AuraCallbackStrc;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140293A70(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140293A70
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_00000001402B13B0(unsigned char nVersion, int nClassId, int nGameType, int nSlot, int nLevel, int nFlags, MonStatsInit* pInit, int bFlag);   // 0x00000001402B13B0
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, const char* pUnused9, int nUnused10);   // 0x00000001403ACFE0
struct Unit;
struct Damage_1403B5C20;
void sub_00000001403B0620(Unit* pUnit, Damage_1403B5C20* pDamage, int nElementalType, int nDamage, int nLength, void* pResistStatId, void* pElementalType);   // 0x00000001403B0620
int sub_000000014045D8B0(D2AuraCallbackStrc const* pAuraCallback, D2UnitStrc* pUnit);   // 0x000000014045D8B0

// The helpers defined inline have no call here: the link inlined them.
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount)
    {
        return;
    }
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nDataSet;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
            {
                pUnit->secondaryFlags |= 8;
            }
        }
    }
    sub_00000001402AA2B0(pUnit);
}

inline int STATLIST_UnitGetBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

// The body of 0x0000000140377340.
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pGame->nSlot;
    tStyle.nThird = pGame->nGameType;
    tStyle.nSecond = pGame->nItemsTxtVersion;
    tStyle.nValue = pGame->nValue108;
    if (!pUnit)
        return tStyle;
    const bool bOwnStyle = pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nFlags & 4);
    if (bOwnStyle)
    {
        Block_140377340 tBlock = pUnit->pMonsterData->tBlock;
        tStyle = tBlock.tStyle;
    }
    return tStyle;
}

__forceinline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline const int& Min(const int& a, const int& b)
{
    if (a < b)
        return a;
    return b;
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, nullptr, 0);
}

// Blows up a corpse: its life sets the damage, part of it as the skill's element, for everything around it.
// 0x000000014045DB10
int sub_000000014045DB10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pCorpse, int nSkillId, int nSkillLevel, bool bSkillFlags)
{
    STATES_ToggleStateOn(pCorpse, 0x68);
    sub_00000001402AA2B0(pCorpse);
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    int nLife = STATLIST_UnitGetBaseStat(pCorpse, 7, 0);
    if (pCorpse->dwUnitType == 1)
    {
        const Style_140377340 tStyle = GetStyle(pGame, pCorpse);
        const int nGameType = tStyle.nThird || tStyle.nValue ? 1 : 0;
        MonStatsInit tInit = {};
        sub_00000001402B13B0(pGame->nItemsTxtVersion, pCorpse->dwClassId, nGameType, tStyle.nFirst, STATLIST_UnitGetStatValue(pCorpse, 12, 0), 1, &tInit, 0);
        nLife = (tInit.nMinHP + tInit.nMaxHP) << 7;
    }
    const int nX = UNITS_GetXPosition(pCorpse);
    const int nY = UNITS_GetYPosition(pCorpse);
    const int nAuraRange = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->auraRange, nSkillId, nSkillLevel);
    const int nFullRange = nAuraRange / 2;
    const int nRange = (nAuraRange + 1) / 2;
    const int nMinDamage = DATATBLS_ApplyRatio(sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel), nLife, 100);
    const int nMaxDamage = DATATBLS_ApplyRatio(sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel), nLife, 100);
    int nDamage = nMinDamage + SEED_RollLimitedRandomNumber(&pCorpse->tSeed, nMaxDamage - nMinDamage);
    const int nCorpseLevel = STATLIST_UnitGetStatValue(pCorpse, 12, 0);
    const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    if (nCorpseLevel && nLevel < nCorpseLevel)
        nDamage = sub_0000000140116EB0(nDamage, nLevel, nCorpseLevel);
    D2DamageStrc tDamage = {};
    if (bSkillFlags)
    {
        tDamage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
        tDamage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
    }
    int nElementPercent = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    nElementPercent = nElementPercent > 0 ? nElementPercent : 0;
    nElementPercent = Min(nElementPercent, 100);
    if (nElementPercent > 0 && pSkillsTxtRecord->nElement)
    {
        const int nElementDamage = DATATBLS_ApplyRatio(nDamage, nElementPercent, 100);
        sub_00000001403B0620(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(&tDamage), pSkillsTxtRecord->nElement, nElementDamage, sub_0000000140293A70(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel), nullptr, nullptr);
        nDamage = DATATBLS_ApplyRatio(nDamage, 100 - nElementPercent, 100);
    }
    tDamage.aDamage[4] = nDamage;
    D2CorpseExplosionArgsStrc tArgs;
    tArgs.pDamage = &tDamage;
    tArgs.nX = nX;
    tArgs.nY = nY;
    tArgs.nFullRangeSq = nFullRange * nFullRange;
    if (!sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, nSkillLevel))
        SKILLS_FindTargetsAtPosition(pGame, pUnit, nX, nY, nRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*, D2UnitStrc*)>(sub_000000014045D8B0), &tArgs, 0);
    return 1;
}
