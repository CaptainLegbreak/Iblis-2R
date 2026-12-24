#include "D2Assert.h"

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
    int nState;                             // 0x20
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
    char unk0x00[0x14];
    int unk0x14;                            // 0x14
    char unk0x18[0x20];
    unsigned short wFlags;                  // 0x38
    char unk0x3A[0xA];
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
struct Record_14006CAE0
{
    char unk0x00[0x1F4];
    int nLifeScale;                         // 0x1F4
};
struct D2MonsterDataStrc
{
    Record_14006CAE0* pMonStatsTxt;         // 0x00
    char unk0x08[0x10];
    unsigned short wNameSeed;               // 0x18
    unsigned short wFlags;                  // 0x1A
    char unk0x1C[0x4];
    unsigned char nUMods[9];                // 0x20
    char unk0x29;
    short nUniqueId;                        // 0x2A
    char unk0x2C[0xC];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
    void* unk0x48;                          // 0x48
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
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char unk0x134[0x14];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_1401B7560
{
    char unk0x00[0x24];
    unsigned char nFlags24;                 // 0x24
    char unk0x25[0x4F];
    short wAuraStat[6];                     // 0x74
    char unk0x80[0x8];
    int dwAuraStatCalc[6];                  // 0x88
    short nState;                           // 0xA0
    char unk0xA2[0x2];
    short nAuraEvent[4];                    // 0xA4
    short nAuraEventFunc[4];                // 0xAC
    char unk0xB4[0x6];
    short nPassiveStat[14];                 // 0xBA
    char unk0xD6[0x2];
    int dwPassiveCalc[14];                  // 0xD8
    char unk0x110[0x2];
    unsigned char nPetType;                 // 0x112
    unsigned char nSpawnMode;               // 0x113
    int nPetMax;                            // 0x114
    short nSumSkill[5];                     // 0x118
    char unk0x122[0x2];
    int dwSumSkillCalc[5];                  // 0x124
    int nSumUMod;                           // 0x138
    short nSumOverlay;                      // 0x13C
    char unk0x13E[0x52];
    int aCalcs[7];                          // 0x190
    char unk0x1AC[0x140];
};
static_assert(sizeof(Record_1401B7560) == 0x2EC, "Record_1401B7560");
struct StatRecord
{
    char unk0x00[0x44];
    short nItemEvent[2];                    // 0x44
    short nItemEventFunc[2];                // 0x48
    char unk0x4C[0xF8];
};
static_assert(sizeof(StatRecord) == 0x144, "StatRecord");
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xF14];
    Record_1401B7560* pSkillsTxt;           // 0x11E8
    union
    {
        int nSkillsTxtRecordCount;          // 0x11F0
        unsigned long long nSkillsTxtSize;  // 0x11F0
    };
    char unk0x11F8[0x70];
    int nRecords_1268;                      // 0x1268
    char unk0x126C[0x24];
    StatRecord* pItemStatCostTxt;           // 0x1290
    union
    {
        int nItemStatCostTxtRecordCount;    // 0x1298
        unsigned long long nItemStatCostTxtSize; // 0x1298
    };
    char unk0x12A0[0x60];
    int nPetTypeTxtRecordCount;             // 0x1300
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

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x000
    unsigned short wResultFlags;            // 0x004
    unsigned short wExtra;                  // 0x006
    int aDamage[14];                        // 0x008
    char damageList[0xD8];                  // 0x040
    int aOtherFields[16];                   // 0x118
};
struct StatList;
struct Unit_140254A60;
struct Entry_140254A60;
struct List;
// 0x0000000141728C80
extern const unsigned char g_0000000141728C80[];
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
unsigned char sub_0000000140281230(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140281230
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct Record_1402B5C00
{
    char unk0x00[0xC];
    int nField0C;                           // 0x0C
};
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
struct Unit;
void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline bool MONSTERS_HasField0C(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return false;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->nItemsTxtVersion, pUnit->nItemsTxtVersion != 1, pUnit->dwClassId);
    return pRecord && pRecord->nField0C;
}

// As 0x0000000140116EB0.
__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (0x10000 < nMultiplier)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

inline int D2_Max(int a, int b)
{
    if (a > b) { return a; } else { return b; }
}

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

inline void D2COMMON_RemoveStatList(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList)
{
    sub_0000000140252850(pUnit->nItemsTxtVersion, pStatList);
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStatList));
}

D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0
void sub_00000001403B3D90(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerId);   // 0x00000001403B3D90
void sub_00000001403B5790(D2UnitStrc* pUnit, int nSkillId, int nLevel, int bFlag);   // 0x00000001403B5790
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x00000001403B6D00
void sub_00000001403B6DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nStat, int nUnused3, int nUnitId, const short* pEvents, const short* pFunctions);   // 0x00000001403B6DF0
void sub_00000001403DCF30(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);   // 0x00000001403DCF30
int sub_000000014044E510(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nUnused3, int nSkillLevel, int nLevel, int nFlag);   // 0x000000014044E510

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

inline void STATLIST_UpdateStatEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nStat, StatRecord* pRecord)
{
    // the callee never reads its fourth argument and the image doesn't set it: what was passed isn't known
    sub_00000001403B6DF0(pGame, pUnit, nStat, 0, pUnit->dwUnitId, pRecord->nItemEvent, pRecord->nItemEventFunc);
}

struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char unk0x01[0x17];
    int aArgs[3];                           // 0x18
    char unk0x24[0x14];
    UnitEvent* pNextUnitEvent;              // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
struct Game;
void Event(Game* pGame, Unit* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    void* unk0x20;                          // 0x20
    void* unk0x28;                          // 0x28
};
struct SlotState_1403E5120;
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001402570B0(D2UnitStrc* pUnit);   // 0x00000001402570B0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
struct AttachExtra
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5, AttachExtra* pExtra);   // 0x0000000140363A00
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
void sub_000000014045C270(Unit* pCaster, Unit* pUnit);   // 0x000000014045C270
struct MonStatsRecord_1402BBF90
{
    char unk0x00[0x50];
    unsigned short wPropStat[5];            // 0x50
    char unk0x5A[0x2];
    int nPropCalc[5];                       // 0x5C
};
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId);   // 0x00000001402BBF90
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId);   // 0x00000001402BC010
int sub_00000001402C20E0(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int nCalc);   // 0x00000001402C20E0
void sub_0000000140256800(int nType, unsigned int* pValue);   // 0x0000000140256800
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_00000001403D5BE0(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);   // 0x00000001403D5BE0

// Decides from an event's three arguments whether it goes.
struct EventFilterObject
{
    virtual ~EventFilterObject();
    virtual bool Match(const int& nArg1, const int& nArg2, const int& nArg3);
};
extern void* g_0000000141733E70[];   // 0x0000000141733E70

struct alignas(16) EventFilterStorage
{
    char aInlineData[0x208];            // 0x00

    __forceinline EventFilterStorage(void** pTable)
    {
        *reinterpret_cast<void***>(aInlineData) = pTable;
    }

    __forceinline unsigned long long& Tag()
    {
        return *reinterpret_cast<unsigned long long*>(aInlineData);
    }

    __forceinline EventFilterObject* GetObject()
    {
        if (Tag() & 1)
            return reinterpret_cast<EventFilterObject*>(Tag() & ~1ull);
        return reinterpret_cast<EventFilterObject*>(this);
    }

    __forceinline bool operator()(int nArg1, int nArg2, int nArg3)
    {
        return GetObject()->Match(nArg1, nArg2, nArg3);
    }

    __forceinline ~EventFilterStorage()
    {
        if (EventFilterObject* pObject = GetObject())
        {
            pObject->~EventFilterObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

inline void SUNIT_ChangeMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    ModeChange tModeChange = {};
    sub_00000001403E5120(pUnit, nMode, reinterpret_cast<SlotState_1403E5120*>(&tModeChange));
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

inline void EVENT_DeleteEventsIf(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, EventFilterStorage&& tFilter)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->nType == nType && tFilter(pEvent->aArgs[0], pEvent->aArgs[1], pEvent->aArgs[2]))
            sub_0000000140335020(pGame, pEvent);
    }
}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline void AIGENERAL_SetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl;
    if (!pUnit->pMonsterData)
        pAiControl = nullptr;
    else
        pAiControl = pUnit->pMonsterData->pAiControl;
    pAiControl->wFlags &= 0xFFFC;
    pAiControl->dwOwnerGUIDEx = nOwnerId;
    pAiControl->dwOwnerTypeEx = nOwnerType;
    pAiControl->pGame = pGame;
}

inline void AIGENERAL_ClearField14(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)
        pUnit->pMonsterData->pAiControl->unk0x14 = 0;
}

inline void MONSTERS_ClearField48(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->unk0x48 = nullptr;
}

inline void SUNIT_ResetTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (!pUnit->pDynamicPath)
        return;
    D2_ASSERT(pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3);
    pUnit->pDynamicPath->pTargetUnit = nullptr;
}

inline void PLAYERPETS_Attach(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, unsigned char nPetType, int nPetMax)
{
    AttachExtra tExtra;
    tExtra.p00 = nullptr;
    tExtra.n08 = 0;
    sub_0000000140363A00(pGame, pOwner, pPet, nPetType, nPetMax, &tExtra);
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax & (nMax - 1)) == 0)
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    return SEED_RollRandomNumber(pSeed) % nMax;
}

inline void MONSTERS_SetNameSeed(D2UnitStrc* pUnit, unsigned short wNameSeed)
{
    D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
    if (pData)
        pData->wNameSeed = wNameSeed;
}

inline void MONSTERS_SetFlag(D2UnitStrc* pUnit, unsigned short wFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->wFlags |= wFlag;
}

inline bool MONSTERS_HasFlag(D2UnitStrc* pUnit, unsigned short wFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->wFlags & wFlag);
}

inline bool MONSTERUNIQUE_CheckUMod(D2UnitStrc* pUnit, unsigned char nUMod)
{
    D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
    if (!pData)
        return false;
    const unsigned char* pUMods = pData->nUMods;
    for (int i = 0; i < 9; ++i)
    {
        if (nUMod && pUMods[i] == nUMod)
            return true;
    }
    return false;
}

inline MonStatsRecord_1402BBF90* MONSTERS_GetPropRecord(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    if (MONSTERS_HasFlag(pUnit, 2))
        return sub_00000001402BC010(pUnit->nItemsTxtVersion, pUnit->pMonsterData->nUniqueId);
    return sub_00000001402BBF90(pUnit->nItemsTxtVersion, pUnit->dwClassId);
}

inline int DATATBLS_Scale4096(int nValue, int nScale)
{
    if (nScale)
    {
        if (nValue > 0x7FFFFFFF / nScale)
            return (nValue >> 12) * nScale;
        return nValue * nScale >> 12;
    }
    return 0;
}

inline void MONSTERS_SetLifeByScale(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return;
    Record_14006CAE0* pMonStatsTxt = pUnit->pMonsterData->pMonStatsTxt;
    if (!pMonStatsTxt)
        return;
    const int nScale = pMonStatsTxt->nLifeScale;
    SetStat(reinterpret_cast<Unit*>(pUnit), 74, DATATBLS_Scale4096(STATLIST_GetMaxLifeFromUnit(pUnit), nScale), 0);
}

inline bool MONSTERS_IsSpecial(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return false;
    const unsigned short wFlags = pUnit->pMonsterData->wFlags;
    if (wFlags & 0xF)
        return true;
    if (wFlags & 0x10)
        return true;
    return false;
}

// Makes a monster the pet of the unit that raised it: a new owner, the skill's stats and level, and what the skill adds on top.
// 0x00000001404527B0
bool sub_00000001404527B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nOwnerGuid, bool bAddUMods)
{
    if (!pUnit || !pPet)
        return false;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return false;
    const unsigned char nType = pSkillsTxt->nPetType;
    unsigned char nPetType = nType;
    if (nType >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeTxtRecordCount)
        nPetType = 21;
    AIGENERAL_SetOwner(pGame, pPet, pUnit->dwUnitId, pUnit->dwUnitType);
    AIGENERAL_ClearField14(pPet);
    pPet->dwFlagEx |= 0x402000E;
    sub_00000001402570B0(pPet);
    SUNIT_ChangeMode(pGame, pPet, 1);
    EVENT_DeleteEventsIf(pGame, pPet, 8, EventFilterStorage(g_0000000141733E70));
    EVENT_DeleteEvent(pGame, pPet, 2);
    Event(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pPet), 2, pGame->dwGameFrame + 15, nullptr, 0, 0, 0);
    pPet->dwFlagEx |= 0x80000000;
    sub_0000000140379F40(pPet, 2, 1);
    MONSTERS_ClearField48(pPet);
    sub_00000001404367B0(pGame, pPet, nullptr, pUnit->nNode);
    SUNIT_ResetTarget(pUnit);
    PLAYERPETS_Attach(pGame, pUnit, pPet, nPetType, SKILLS_Calc(pGame, pUnit, pSkillsTxt->nPetMax, nSkillId, nSkillLevel));
    if (!(MONSTERS_GetData(pPet)->wFlags & 0xE))
        MONSTERS_SetNameSeed(pPet, SEED_RollLimitedRandomNumber(&pPet->pSeed, 0x10000));
    MONSTERS_SetFlag(pPet, 0x800);
    if (bAddUMods)
    {
        for (int i = 1; i <= 4; ++i)
        {
            const int nUMod = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[i], nSkillId, nSkillLevel);
            if (nUMod <= 0 || nUMod >= 45)
                break;
            if (!MONSTERUNIQUE_CheckUMod(pPet, nUMod))
                sub_00000001403DCF30(pGame, pPet, nUMod, 1);
        }
        const int nPetLevel = STATLIST_UnitGetStatValue(pPet, 12, 0);
        const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
        if (nPetLevel && nLevel < nPetLevel)
            SetStat(reinterpret_cast<Unit*>(pPet), 12, nLevel, 0);
    }
    sub_000000014045C8F0(pGame, pUnit, pPet, nSkillId, nSkillLevel, nOwnerGuid, 0);
    sub_000000014045C270(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Unit*>(pPet));
    MonStatsRecord_1402BBF90* pProps = MONSTERS_GetPropRecord(pPet);
    if (pProps)
    {
        int i = 0;
        int* pCalc = pProps->nPropCalc;
        unsigned short* pStat = pProps->wPropStat;
        for (; i < 5; ++i, ++pStat, ++pCalc)
        {
            const int nStat = *pStat;
            if (nStat < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
            {
                StatRecord* pRecord = sub_00000001400F94C0(pGame->nItemsTxtVersion, nStat);
                if (pRecord)
                {
                    unsigned int nValue = sub_00000001402C20E0(pGame->nItemsTxtVersion, pPet, pUnit, *pCalc);
                    sub_0000000140256800(nStat, &nValue);
                    SetStat(reinterpret_cast<Unit*>(pPet), nStat, nValue, 0);
                    STATLIST_UpdateStatEvents(pGame, pPet, nStat, pRecord);
                }
            }
        }
    }
    const int nKeepsLife = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[6], nSkillId, nSkillLevel);
    if (nKeepsLife != 1)
        MONSTERS_SetLifeByScale(pPet);
    if (nKeepsLife == 1 || nKeepsLife == 0 && MONSTERS_IsSpecial(pPet))
        SetStat(reinterpret_cast<Unit*>(pPet), 74, 0, 0);
    if (MONSTERUNIQUE_CheckUMod(pPet, 30))
        sub_00000001403D5BE0(pPet, 30, static_cast<unsigned char>(pPet->pMonsterData->wFlags) >> 3 & 1);
    return true;
}
