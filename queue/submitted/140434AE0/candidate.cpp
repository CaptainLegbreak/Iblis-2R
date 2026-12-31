#include <string.h>
#include <string.h>
#include "D2Assert.h"

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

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
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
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

    inline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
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
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
    int nTargetType;                        // 0x2C
    int nTargetGUID;                        // 0x30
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
    char unk0x08[0x10];
    D2SkillStrc* pUsedSkill;                // 0x18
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
    char unk0x40[0xC];
    int nFrame;                             // 0x04C
    int nLastFrame;                         // 0x050
    char unk0x54[0x8];
    int nCurrentFramePrecise;                     // 0x05C
    char unk0x60[0x4];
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
    char unk0x000[0x298];
    int nStatesTxtRecordCount;                // 0x298
    char unk0x29C[0xCC4];
    int nMonStatsTxtRecordCount;              // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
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

struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char unk0x01[0x3];
    int nExpireFrame;                       // 0x04
    char unk0x08[0x30];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct Record_1401B7560
{
    char unk0x00[0x29];
    unsigned char bAlwaysHit : 1;           // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nHitClass;                          // 0x18C
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0xAD];
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x36];
    unsigned char nElement;                 // 0x284
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
void sub_000000014032DCA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x000000014032DCA0
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
// iblis: differs the types this unit names for the same objects
struct Unit;
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
// iblis: differs the types this unit names for the same objects
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70
// iblis: differs the types this unit names for the same objects
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014034FC30
struct Damage_140369EF0;
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0

struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
struct D2SequenceTxt
{
    char unk0x00[0x5];
    unsigned char nHit;                     // 0x05
};
struct Info_1402387A0
{
    D2SequenceTxt* pData;               // 0x00
    char unk0x08[0x4];
    int nHeight;                            // 0x0C
};
struct Object_1402387A0;
Info_1402387A0* sub_000000014028B420(Object_1402387A0* pObject);   // 0x000000014028B420
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x00000001403D5DA0
void sub_000000014036F100(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014036F100
D2UnitStrc* sub_0000000140434A20(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nLast);   // 0x0000000140434A20

__forceinline D2SkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
}

__forceinline D2SequenceTxt* UNITS_GetSequence(D2UnitStrc* pUnit)
{
    Info_1402387A0* pInfo = sub_000000014028B420(reinterpret_cast<Object_1402387A0*>(pUnit));
    return pInfo ? pInfo->pData : nullptr;
}

__forceinline int UNITS_GetSequenceFrames(D2UnitStrc* pUnit)
{
    Info_1402387A0* pInfo = sub_000000014028B420(reinterpret_cast<Object_1402387A0*>(pUnit));
    if (!pInfo)
        return 0;
    return pInfo->nHeight;
}

// The frame before the sequence's first one with no hit, 7 without a sequence.
__forceinline int UNITS_GetSequenceHitFrame(D2UnitStrc* pUnit)
{
    D2SequenceTxt* pSequence = UNITS_GetSequence(pUnit);
    if (!(pSequence)) return 7; 
        const int nFrames = UNITS_GetSequenceFrames(pUnit);
        for (int i = 0; i < nFrames; ++i)
        {
            if (!pSequence->nHit)
                return i - 1;
        }
     return 7;
}

__forceinline short MONSTERS_ValidateMonsterId(int nVersion, int nId)
{
    if (nId < 0 || nId >= DATATBLS_GetDataTables(static_cast<unsigned char>(nVersion))->nMonStatsTxtRecordCount)
        return -1;
    return nId;
}

__forceinline short MONSTERS_GetBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return -1;
    int nId = pUnit->dwClassId;
    Record_1400670E0* pMonStatsTxt = sub_00000001400670E0(pUnit->nItemsTxtVersion, nId);
    if (pMonStatsTxt)
        nId = pMonStatsTxt->nBaseId;
    return MONSTERS_ValidateMonsterId(pGame->nItemsTxtVersion, nId);
}

inline unsigned short SKILLS_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel)
{
    const bool bAlwaysHit = pSkillsTxt->bAlwaysHit;
    return SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), bAlwaysHit, 0);
}

// The frame of the unit's first event of a type.
__forceinline int EVENT_GetEventFrame(D2UnitStrc* pUnit, int nType)
{
    int nFrame = 0;
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == nType && pEvent->nExpireFrame > 0 && (pEvent->nExpireFrame < nFrame || nFrame == 0))
            nFrame = pEvent->nExpireFrame;
    }
    return nFrame;
}

__forceinline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}

__forceinline void EVENT_EndAttackNextFrame(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    EVENT_DeleteEvent(pGame, pUnit, 1);
    EVENT_ScheduleTimer(pGame, pUnit, 1, pGame->dwGameFrame + 1, nullptr, 0, 0, 0);
}

__forceinline const int& D2_Max(const int& a, const int& b)
{
    return a > b ? a : b;
}

// Fury: strikes the target, then goes on to the next one near by, one hit after the other.
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}
inline int SKILLS_GetFlags(D2SkillStrc* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->nFlags;
}
inline void SKILLS_SetFlags(D2SkillStrc* pSkill, int nFlags)
{
    if (pSkill)
        pSkill->nFlags = nFlags;
}

// 0x0000000140434AE0
int sub_0000000140434AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    int nFrames = 15;
    if (UNITS_GetSequence(pUnit))
        nFrames = UNITS_GetSequenceFrames(pUnit);
    const int& nTargetType = pSkill->nTargetType;
    const int nHitFrame = UNITS_GetSequenceHitFrame(pUnit);
    const int nTargetGUID = pSkill->nTargetGUID;
    D2UnitStrc* pTarget = nullptr;
    if (nTargetType != 6)
        pTarget = sub_000000014032BC80(pGame, nTargetType, nTargetGUID);
    const int nFlags = SKILLS_GetFlags(pSkill);
    if (nFlags & 1)
    {
        int nRange = 0;
        if (pUnit->dwUnitType == 1 && (nFlags & 2))
            nRange = 3;
        if (pTarget && sub_000000014023C6E0(pUnit, pTarget, nRange, nullptr))
        {
            SKILLS_SetFlags(pSkill, 0);
            sub_000000014032DCA0(pGame, pUnit, nHitFrame + 1);
            sub_000000014036F100(pUnit, nSkillId);
            return 1;
        }
        if (nFlags & 2)
        {
            SKILLS_SetFlags(pSkill, 0);
            sub_000000014036F100(pUnit, nSkillId);
            pTarget = sub_0000000140434A20(pGame, pUnit, nTargetGUID);
            if (pTarget && sub_000000014023C6E0(pUnit, pTarget, 0, nullptr))
            {
                pSkill->nTargetType = UNITS_GetUnitType(pTarget);
                pSkill->nTargetGUID = UNITS_GetUnitId(pTarget);
                sub_000000014032DCA0(pGame, pUnit, nHitFrame + 1);
                return 1;
            }
            if (MONSTERS_GetBaseId(pGame, pUnit) != 436 || MONSTERS_GetBaseId(pGame, pUnit) != 441)
                EVENT_EndAttackNextFrame(pGame, pUnit);
            return 0;
        }
        if (pUnit->dwUnitType == 0 || (pUnit->nCurrentFramePrecise >> 8) >= nHitFrame)
        {
            sub_000000014032DCA0(pGame, pUnit, 0);
            SKILLS_SetFlags(pSkill, 0x1001);
        }
        EVENT_DeleteEvent(pGame, pUnit, 0);
        EVENT_ScheduleTimer(pGame, pUnit, 0, pGame->dwGameFrame + 1, nullptr, 1, 0, 0);
        pUnit->dwFlagEx &= ~0x40;
        return 1;
    }
    SKILLS_SetFlags(pSkill, 0);
    pSkill->nTargetType = 6;
    pSkill->nTargetGUID = 0;
    sub_000000014036F100(pUnit, nSkillId);
    const int nEventFrame = EVENT_GetEventFrame(pUnit, 1);
    const int nFrame = nFrames + (pGame->dwGameFrame - nEventFrame);
    const int nMinFrame = nHitFrame + 1;
    sub_000000014032DCA0(pGame, pUnit, D2_Max(nFrame, nMinFrame));
    pUnit->dwFlagEx |= 0x40;
    if (!pTarget)
    {
        pTarget = sub_0000000140434A20(pGame, pUnit, -1);
        if (!pTarget)
        {
            EVENT_EndAttackNextFrame(pGame, pUnit);
            return 0;
        }
    }
    if (!sub_000000014023C6E0(pUnit, pTarget, pUnit->dwUnitType == 1 ? 3 : 1, nullptr))
        return 1;
    if (!SUNIT_IsAlive(pUnit))
        return 1;
    D2DamageStrc tDamage = {};
    if (pUnit->dwUnitType == 0)
        tDamage.wResultFlags = SKILLS_GetResultFlags(pGame, pUnit, pTarget, pSkillsTxt, nSkillId, nSkillLevel) | 8;
    else
        tDamage.wResultFlags = 9;
    tDamage.aDamage[5] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
    if (pSkillsTxt->nElement > 0)
    {
        tDamage.aOtherFields[13] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[3], nSkillId, nSkillLevel);
        if (tDamage.aOtherFields[13] > 0)
            reinterpret_cast<unsigned char*>(&tDamage.aOtherFields[12])[1] = pSkillsTxt->nElement;
    }
    sub_0000000140369EF0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_140369EF0*>(&tDamage), nSkillId, nSkillLevel);
    if (pUnit->dwUnitType == 1)
    {
        int nMode;
        switch (MONSTERS_ValidateMonsterId(pGame->nItemsTxtVersion, pUnit->dwClassId))
        {
        case 73:
            nMode = 8;
            break;
        case 211:
        case 436:
            nMode = 5;
            break;
        default:
            nMode = 4;
            break;
        }
        MONSTERMODE_UpdateModeAttackStats(pUnit, nMode);
    }
    const unsigned char nSrcDam = pSkillsTxt->nSrcDam;
    tDamage.aOtherFields[11] = 0x70;
    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &tDamage, nSrcDam);
    Drain(pGame, pUnit, pTarget, 0, true);
    UNITS_SetOverlay(pTarget, 0x93);
    return 1;
}
