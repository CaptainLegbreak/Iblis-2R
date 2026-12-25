// Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo038_FistsOfFire_BladesOfIce_ProgressiveFn2 (1.14d,
// Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT): the second charge of the progressive fire/ice strike, the rolled
// damage copied onto every aura target around the struck position.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2RoomPositionStrc;
struct D2SkillsTxt;
struct D2UnitStrc;
struct D2AuraCallbackStrc;
struct D2WarlockDamagePayload;

typedef int (*DamageFinderCallback)(D2AuraCallbackStrc* pContext, D2UnitStrc* pTarget);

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

    __forceinline ~DamageList()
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
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    char unk0x08[0x10];
    int nTickCount;
    int dwEnDmgPct;
    char unk0x20[0x20];
    DamageList damageList;                  // 0x40
    char unk0x118[0x2C];
    int nEffectParam;
    char unk0x148[0x10];
    DamageCallbackStorage callback;         // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    char unk0x74[0x10];
    int dwAuraRangeCalc;                    // 0x84
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x8];
    unsigned int mode;                // 0x0C
    char unk0x10[0x28];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

const D2SkillsTxt* sub_0000000140067390(unsigned char nItemsTxtVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void Drain(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
// iblis: differs the same object under the type this unit uses
int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140368A20
int sub_00000001403FE140(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x00000001403FE140
int sub_000000014028D240(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs the same object under the type this unit uses
void D2GAME_RollPhysicalDamage(D2UnitStrc*, D2DamageStrc*, int, int);   // 0x000000014036A060
struct Unit;
struct Damage_140369EF0;
int RollElements(Unit* pUnit, Damage_140369EF0* pDamage, int nSkill, int nLevel);   // 0x0000000140369EF0
bool sub_0000000140361200(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140361200
// iblis: differs the same object under the type this unit uses
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, DamageFinderCallback pfCallback, const D2WarlockDamagePayload* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403612D0
// iblis: differs the same object under the type this unit uses
int sub_00000001403FDF10(D2AuraCallbackStrc*, D2UnitStrc*);   // 0x00000001403FDF10

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

inline void SKILLS_IterateAuraTargetsAround(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, nTargetFilter, pCallback, pPayload, nFlags, 0, -1);
}

// 0x00000001403FE320
int SKILLS_SrvDo038_FistsOfFire_BladesOfIce_ProgressiveFn2(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (pTarget)
    {
        Drain(pGame, pUnit, pTarget, 0, true);
    }

    if (UNITS_IsDead(pUnit))
    {
        return 1;
    }

    int nX;
    int nY;
    if (!sub_0000000140368A20(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    int nRange = sub_00000001403FE140(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nRange)
    {
        nRange = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    }

    D2DamageStrc damage = {};
    D2GAME_RollPhysicalDamage(pUnit, &damage, nSkillId, nSkillLevel);
    RollElements((Unit*)pUnit, (Damage_140369EF0*)&damage, nSkillId, nSkillLevel);
    damage.wResultFlags |= 1;
    damage.dwHitFlags |= 1;
    if (!sub_0000000140361200(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        SKILLS_IterateAuraTargetsAround(pGame, pUnit, nX, nY, nRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<DamageFinderCallback>(sub_00000001403FDF10), reinterpret_cast<const D2WarlockDamagePayload*>(&damage), 0, "", 0);
    }

    return 1;
}
