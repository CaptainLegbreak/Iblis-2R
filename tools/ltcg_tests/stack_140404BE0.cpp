// Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo051_MindBlast (1.14d, Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT): rolls
// the skill's damage once and applies it, with the curse-resistance and conversion parameters, to every aura target
// around the target position.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2AuraCallbackStrc;
struct D2GameStrc;
struct D2SkillsTxt;
struct D2SrvDo51Strc;
struct D2UnitStrc;

typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);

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
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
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
    char unk0x88[0xFE];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    char unk0x18C[0x4];
    unsigned int dwCalc[4];                 // 0x190
    char unk0x1A0[0x24];
    int n1C4;                               // 0x1C4
};

struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct D2SrvDo51Strc
{
    D2DamageStrc* pDamage;                  // 0x00
    int nMonCurseResSubstraction;           // 0x08
    int nParam1;                            // 0x0C
    int nParam2;                            // 0x10
    char unk0x14[0x4];
};

const D2SkillsTxt* sub_0000000140067390(unsigned char nItemsTxtVersion, int nSkill);   // 0x0000000140067390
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

int SKILLS_AuraCallback_MindBlast(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x0000000140404AD0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nUnused, int nUnused9, int nUnused10);   // 0x00000001403612D0
// iblis: differs the same object under the type this unit uses

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2CoordStrc& tCoord, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nUnused)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = tCoord.nX;
    tPosition.nY = tCoord.nY;
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nUnused, 0, 0);
}

inline int SKILLS_GetParamFromSkillId(D2GameStrc* pGame, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->n1C4;
}

// 0x0000000140404BE0
int SKILLS_SrvDo051_MindBlast(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2CoordStrc tCoord;
    if (!sub_0000000140368A20(pGame, pUnit, &tCoord.nX, &tCoord.nY))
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
    damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
    damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;

    D2SrvDo51Strc args;
    args.pDamage = &damage;
    args.nMonCurseResSubstraction = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    args.nParam1 = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    args.nParam2 = SKILLS_GetParamFromSkillId(pGame, nSkillId);
    if (!sub_0000000140361200(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        SKILLS_FindTargetsAtPosition(pGame, pUnit, tCoord, nRange, pSkillsTxtRecord->dwAuraFilter, SKILLS_AuraCallback_MindBlast, &args, 0);
    }

    return 1;
}
