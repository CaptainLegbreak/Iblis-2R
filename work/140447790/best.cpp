// SKILLS_SrvDo033_PsychicHammer (D2Game server skill table slot 32, between SrvDo034 and generic slot 31).
// Adapted from matched 140444680 and Iblis-Codex SKILLS_SrvDo033_PsychicHammer.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct Object_1402019A0;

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
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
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

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aInline[0xC0];

    __forceinline DamageList()
        : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0),
          nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
            reinterpret_cast<const DamageAllocatorVTable*>(*reinterpret_cast<void**>(pAllocator))->pfFree(pAllocator, pAllocation);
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

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nFlags;                   // 0x1A
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x40[0x48];
    void* pStatList;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};

struct Record_14006CD90
{
    char unk0x00[0x190];
    int dwCalc[4];                          // 0x190
};

struct Record_1400F94C0
{
    char aData[0x144];
};

struct Record_14006CAE0
{
    char unk0x00[0x3C];
    unsigned char nFlags;                   // 0x3C
};

struct Record_1402B5C00
{
    char unk0x00[0x0C];
    int nValue;                             // 0x0C
};

Record_14006CD90* sub_000000014006CD90(unsigned char nVersion, int nSkillId);   // 0x000000014006CD90
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
int sub_0000000140250F10(void* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250F10
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* sub_000000014027EBF0(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403B5D90(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5D90
int sub_00000001403B5C20(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
void sub_0000000140398940(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void sub_000000014039A0C0(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline bool DUNGEON_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = sub_000000014027EBF0(pUnit);
    int bInTown = 0;
    if (pRoom)
        bInTown = DUNGEON_IsTownLevel(pRoom->data->pLevel->nLevelId);
    return bInTown;
}

inline int SKILLS_SrvSt22_PsychicHammer(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    if (UNITS_IsInTown(pUnit) || UNITS_IsInTown(pTarget))
        return 0;
    switch (pTarget->dwUnitType)
    {
    case 0:
    case 1:
        return 1;
    default:
        return 0;
    }
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, int nLayer)
{
    if (!pUnit || !pUnit->pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pUnit->pStatList, (nStat << 16) | nLayer, pRecord);
}

inline int MONSTERS_GetHirelingTypeId(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->nItemsTxtVersion, pUnit->nItemsTxtVersion != pUnit->dwUnitType, pUnit->dwClassId);
    return pRecord && pRecord->nValue != 0;
}

inline int MONSTERS_IsBoss(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags & 0x40;
}

inline int MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    return pUnit->pMonsterData && (pUnit->pMonsterData->nFlags & nFlag);
}

inline int SKILLS_EvaluateSkillFormula(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nLevel);
}

// 0x0000000140447790
int SKILLS_SrvDo033_PsychicHammer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_14006CD90* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;

    if (!SKILLS_SrvSt22_PsychicHammer(pGame, pUnit))
        return 0;

    D2UnitStrc* pTargetUnit = SUNIT_GetTargetUnit(pGame, pUnit);

    D2DamageStrc damage = {};
    sub_00000001403B5D90(pUnit, &damage, nSkillId, nSkillLevel);
    sub_00000001403B5C20(pUnit, &damage, nSkillId, nSkillLevel);
    sub_0000000140398940(pGame, pUnit, pTargetUnit, 1, &damage);
    damage.wResultFlags |= 1;

    const int nTargetLevel = STATLIST_UnitGetStatValue(pTargetUnit, 12, 0);
    int nLevel = nTargetLevel + nSkillLevel - STATLIST_UnitGetStatValue(pTargetUnit, 12, 0);
    if (nLevel < 1)
        nLevel = 1;
    if (nLevel > nSkillLevel)
        nLevel = nSkillLevel;

    int nChance;
    if (!(pTargetUnit && pTargetUnit->dwUnitType == 0) && !MONSTERS_GetHirelingTypeId(pTargetUnit))
    {
        if (MONSTERS_IsBoss(pTargetUnit))
            nChance = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nLevel);
        else if (MONSTERUNIQUE_CheckMonTypeFlag(pTargetUnit, 8))
            nChance = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nLevel);
        else
            nChance = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nLevel);
    }
    else
    {
        nChance = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel);
    }

    if (nChance > 0)
    {
        unsigned __int64 lSeed = (unsigned __int64)pUnit->pSeed.nHighSeed + (unsigned __int64)pUnit->pSeed.nLowSeed * 0x6AC690C5;
        pUnit->pSeed.nHighSeed = (unsigned int)(lSeed >> 32);
        pUnit->pSeed.nLowSeed = (unsigned int)lSeed;
        if ((int)((unsigned int)lSeed % 100) < nChance)
            damage.wResultFlags |= 8;
    }

    if (!(STATLIST_UnitGetStatValue(pTargetUnit, 6, 0) & 0xFFFFFF00))
        damage.wResultFlags |= 2;

    sub_000000014039A0C0(pGame, pUnit, pTargetUnit, &damage);
    return 1;
}
