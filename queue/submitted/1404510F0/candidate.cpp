// Source/D2Game/Skills/SkillAss.cpp
// Server skill do function 142 (Iblis-Codex SKILLS_SrvDo142_ApplyAreaCombat, 1.14d; D2MOO, MIT): rolls the skill's
// physical and elemental damage once and applies it to every aura target in range through the area callback.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AuraCallbackContextStrc;
struct D2GameStrc;
struct D2RoomPositionStrc;
struct D2SkillsTxt;
struct D2SrvDo142Strc;
struct D2UnitStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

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
    unsigned char nDataSet;                 // 0x106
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
    int nEffectParam;                       // 0x18C
    char unk0x190[0xBD];
    unsigned char nHitClass;                // 0x24D
    char unk0x24E[0x2];
};

struct D2SrvDo142Strc
{
    D2SkillsTxt* pSkillsTxtRecord;    // 0x00
    D2DamageStrc* pDamage;                  // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    unsigned short nResultFlags;            // 0x18
    char unk0x1A[0x2];
    unsigned int nHitFlags;                 // 0x1C
    unsigned char nSrcDam;                  // 0x20
    char unk0x21[0x7];
};

struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nDataSet, int nSkill);   // 0x000000014006CD90
int sub_0000000140449750(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140449750
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nDataSet, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_00000001403B5D90(D2UnitStrc*, D2DamageStrc*, int, int);   // 0x00000001403B5D90
struct Unit;
struct Damage_1403B5C20;
int RollElements(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
struct Game;
struct Object_1402019A0;
struct Skill;
bool sub_00000001403ACF10(Game* pGame, Object_1402019A0* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x00000001403ACF10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2AuraCallbackStrc;
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
struct D2AuraCallbackStrc;
int sub_0000000140450EF0(D2AuraCallbackStrc const* pContext, D2UnitStrc* pTarget);   // 0x0000000140450EF0

inline void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, nTargetFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*,D2UnitStrc*)>(pCallback), reinterpret_cast<void*>(pPayload), nFlags, 0, 1);
}

// 0x00000001404510F0
int Combat(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nDataSet, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nRange = sub_0000000140449750(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nRange)
    {
        nRange = sub_00000001402C1610(pGame->nDataSet, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    }

    D2DamageStrc damage = {};
    damage.dwHitFlags = 2;
    sub_00000001403B5D90(pUnit, &damage, nSkillId, nSkillLevel);
    RollElements(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(&damage), nSkillId, nSkillLevel);
    if (pSkillsTxtRecord->nEffectParam)
    {
        damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
    }

    D2SrvDo142Strc args;
    args.pSkillsTxtRecord = pSkillsTxtRecord;
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.pDamage = &damage;
    args.nResultFlags = pSkillsTxtRecord->wResultFlags;
    args.nHitFlags = pSkillsTxtRecord->dwHitFlags;
    args.nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!sub_00000001403ACF10(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1402019A0*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, nSkillLevel))
    {
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<DamageFinderCallback>(reinterpret_cast<int(*)(D2AuraCallbackContextStrc*, D2UnitStrc*)>(sub_0000000140450EF0)), reinterpret_cast<D2WarlockDamagePayload*>(&args), 0, "", 0);
    }

    return 1;
}
