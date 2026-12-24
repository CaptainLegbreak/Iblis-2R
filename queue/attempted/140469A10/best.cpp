#include "D2Assert.h"

struct D2DamageStrc;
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
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x65];
    int nSkillUseCounter;                   // 0x16C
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
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pNextList;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
};
struct AiCommand
{
    AiCommand* pNextCommand;                // 0x00
    char unk0x08[0x8];
    int nCommand;                           // 0x10
    int nParam[4];                          // 0x14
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
    char unk0x24[0x4];
    unsigned char nField28;                 // 0x28
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2SkillIdStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillIdStrc* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x4];
    int nFlags;                             // 0x14
    char unk0x18[0xC];
    unsigned int nParam1;                   // 0x24
    int nParam2;                            // 0x28
    int nParam3;                            // 0x2C
    unsigned int nParam4;                   // 0x30
    char unk0x34[0x4];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nFlags4C;                           // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0xC];
    int nFrame;                             // 0x04C
    int nLastFrame;                         // 0x050
    char unk0x54[0x10];
    int nFrameSpeed;                        // 0x064
    char unk0x68[0x20];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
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
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;                // 0x2D0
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && !pSkill->nFlags4C)
        {
            if (!(pBest)) { pBest = pSkill; } else { if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill; }
        }
    }
    return pBest;
}

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char unk0x01[0x17];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNextUnitEvent;              // 0x38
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
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
struct Record_1401B7560
{
    char unk0x00[0x25];
    unsigned char nFlags25;                 // 0x25
    char unk0x26[0x5E];
    int nAuraRangeCalc;                     // 0x84
    char unk0x88[0x18];
    short nAuraState;                       // 0xA0
    char unk0xA2[0x122];
    int nPeriod;                            // 0x1C4
};
struct List;
struct Object_1402019A0;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001402948B0(int nX, int nY, D2UnitStrc* pUnit, unsigned int dwMask);   // 0x00000001402948B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
D2UnitStrc* sub_00000001403AF9F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nSkillUse, int nMissileId, int nX, int nY);   // 0x00000001403AF9F0
void sub_00000001403BAD30(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkillId, unsigned short nSkillLevel, int nX, int nY, unsigned char nKind);   // 0x00000001403BAD30
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0

__forceinline void EVENT_DeleteEventWithSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, int nSkillId)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->pNextUnitEvent;
            if (pEvent->nType == nType && (!nSkillId || pEvent->nSkillId == nSkillId))
                sub_0000000140335020(pGame, pEvent);
        }
    }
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
    }
    return false;
}

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    return pRoom && DUNGEON_IsTownLevel(pRoom->pDrlgRoom->pLevel->nLevelId);
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline void D2COMMON_RemoveStatList(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList)
{
    sub_0000000140252850(UNITS_GetVersion(pUnit), pStatList);
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStatList));
}

inline D2SeedStrc* UNITS_GetSeedOf(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int SKILLS_GetPeriod(D2GameStrc* pGame, int nSkillId)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    return pSkillsTxt->nPeriod;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Goes off from time to time while the skill's state is on: sends one missile to a random free place in range, not in a town.
// 0x0000000140469A10
int sub_0000000140469A10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
    {
        EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (nSkillId >= 0 && nSkillLevel > 0)
    {
    if (pSkillsTxt->nAuraState >= 0 && pSkillsTxt->nAuraState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
    if (!sub_000000014029D380(pUnit, pSkillsTxt->nAuraState))
    {
        EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (!(pSkillsTxt->nFlags25 & 1) && DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        D2StatListStrc* pStatList = sub_0000000140254A60(pUnit, pSkillsTxt->nAuraState);
        if (pStatList)
            D2COMMON_RemoveStatList(pGame, pUnit, pStatList);
        sub_000000014029D1C0(pUnit, pSkillsTxt->nAuraState, 0);
        EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    const int nMissileId = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId);
    D2SeedStrc* pSeed = UNITS_GetSeedOf(pUnit);
    if (pSkill && pSeed)
    {
    const int nRange = SKILLS_Calc(pGame, pUnit, pSkillsTxt->nAuraRangeCalc, nSkillId, nSkillLevel);
    if (nRange <= 0)
    {
        EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    const int nFrame = pGame->dwGameFrame + SKILLS_GetPeriod(pGame, nSkillId);
    EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
    Event(pGame, pUnit, 5, nFrame, nullptr, nSkillId, nSkillLevel, pUnit->dwOwnerGUID);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_IsTownLevel(pRoom->pDrlgRoom->pLevel->nLevelId))
        return 0;
    pSeed->nLowSeed = pSkill->nParam1;
    pSeed->nHighSeed = 666;
    pSkill->nParam1 = static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % 1000000;
    unsigned int nX = UNITS_GetXPosition(pUnit);
    long long nY = UNITS_GetYPosition(pUnit);
    for (int i = 0; i < 5; ++i)
    {
        nX = UNITS_GetXPosition(pUnit) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange + 1) - nRange;
        nY = UNITS_GetYPosition(pUnit) + SEED_RollLimitedRandomNumber(pSeed, 2 * nRange + 1) - nRange;
        if (!sub_00000001402948B0(nX, nY, pUnit, 0x805))
            continue;
        pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
        if (!pRoom || sub_00000001402AB0A0(pRoom, nX, nY, 1))
            continue;
        sub_00000001403AF9F0(pGame, pUnit, nSkillId, nSkillLevel, pUnit->dwOwnerGUID, (sub_00000001404495E0(pUnit, nSkillId)), nX, nY);
        sub_00000001403BAD30(pUnit, nullptr, nSkillId, nSkillLevel, nX, nY, 0);
        return 1;
    }
    return 0;
    }
    EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
    return 0;
    }
    EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
    return 0;
    }
    EVENT_DeleteEventWithSkill(pGame, pUnit, 5, nSkillId);
    return 0;
}
