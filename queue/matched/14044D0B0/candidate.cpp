#include "D2Assert.h"

// The helpers defined inline have no call here: the link inlined them.

struct D2DynamicPathStrc;
struct Game;
struct Record_1400F94C0;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct StatList;
struct Object_1402019A0;
struct Record_140292CD0;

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
    bool bEffectEnabled;
    unsigned char nConvType;
    char unk0x14A[0x2];
    int dwConvPct;
    char unk0x150[0x8];
    DamageCallbackStorage callback;         // 0x158
};

struct Game
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2SkillsTxt
{
    char p000[0x29];
    unsigned char nFlags29;                 // 0x029
    char p02A[0x166];
    unsigned int dwCalc[4];                 // 0x190
    char p1A0[0x34];
    int n1D4;                               // 0x1D4
    char p1D8[0x57];
    unsigned char n22F;                     // 0x22F
    char p230[0x1D];
    unsigned char nHitClass;                // 0x24D
    char p24E[0x36];
    unsigned char nEType;                   // 0x284
};

struct Object_1402019A0
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    StatList* pStatListEx;          // 0x88
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nType;                    // 0x1BD
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    Object_1402019A0* pTargetUnit;                // 0x70
};

struct Record_140292CD0
{
    char unk0x00[0x240];
    int nBase;                              // 0x240
    int nPerLevel;                          // 0x244
    int nCalc;                              // 0x248
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

D2SkillsTxt* sub_000000014006CD90(unsigned char nDataSet, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nValue, int nId, int nArg);   // 0x00000001402C1610
Record_1400F94C0* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayer_StatId, Record_1400F94C0* pItemStatCostTxtRecord);   // 0x0000000140250F10
int sub_0000000140291880(Object_1402019A0* pUnit);   // 0x0000000140291880
unsigned short SUNITDMG_GetResultFlags(Game* pGame, Object_1402019A0* pAttacker, Object_1402019A0* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
// iblis: differs the same object under the type this unit uses
void sub_000000014039BF90(Game* pGame, Object_1402019A0* pAttacker, Object_1402019A0* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses

inline int sub_0000000140292CD0(Object_1402019A0* pUnit, int nId, int nLevel)
{
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->nType;
    Record_140292CD0* pRecord = (Record_140292CD0*)sub_000000014006CD90(nVersion, nId);
    if (!pRecord)
        return 0;
    if (nLevel <= 0)
        return 0;
    if (pRecord->nCalc != -1)
        return sub_00000001402C1610(nVersion, pUnit, pRecord->nCalc, nId, nLevel);
    return pRecord->nBase + (nLevel - 1) * pRecord->nPerLevel;
}

inline int STATLIST_UnitGetStatValue(Object_1402019A0* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;
    Record_1400F94C0* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->nType, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return sub_0000000140250F10(pStatListEx, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

void sub_00000001404491E0(Game* pGame, Object_1402019A0* pUnit, D2DamageStrc* pDamage);   // 0x00000001404491E0
// iblis: differs the same objects under the type names this unit uses
int sub_00000001403B5C20(Object_1402019A0* pUnit, D2DamageStrc* pDamage, int nSkill, int nLevel);   // 0x00000001403B5C20
// iblis: differs the same objects under the type names this unit uses
void sub_00000001403955A0(Game* pGame, Object_1402019A0* pAttacker, Object_1402019A0* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x00000001403955A0
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140449360(Game* pGame, Object_1402019A0* pUnit, D2DamageStrc* pDamage);   // 0x0000000140449360
// iblis: differs the same objects under the type names this unit uses

// SKILLS_AllocDragonClawCombat (1.14d 0x005D6200, body from Iblis-Codex): one claw's hit on the target, with its elemental share.
// 0x000000014044D0B0
void sub_000000014044D0B0(Game* pGame, Object_1402019A0* pUnit, Object_1402019A0* pTarget, int nSkill, int nLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nDataSet, nSkill);
    if (!pSkillsTxt)
        return;
    D2DamageStrc tDamage = {};
    const int nToHit = STATLIST_UnitGetStatValue(pUnit, 0x145, 0) + sub_0000000140292CD0(pUnit, nSkill, nLevel);
    bool bAlwaysHit = (pSkillsTxt->nFlags29 & static_cast<unsigned char>(0x1u)) != 0;
    if (pSkillsTxt->n1D4 == 1)
    {
        D2_ASSERT(pUnit);
        bAlwaysHit = sub_0000000140291880(pUnit) >= pSkillsTxt->n22F;
    }
    tDamage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, nToHit, bAlwaysHit, 0);
    if (tDamage.wResultFlags & 1)
    {
        tDamage.dwHitFlags |= 2;
        sub_00000001404491E0(pGame, pUnit, &tDamage);
        tDamage.dwEnDmgPct += sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxt->dwCalc[0], nSkill, nLevel);
        if (pSkillsTxt->nEType > 0)
        {
            tDamage.dwConvPct = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxt->dwCalc[3], nSkill, nLevel);
            if (tDamage.dwConvPct > 0)
                tDamage.nConvType = pSkillsTxt->nEType;
            sub_00000001403B5C20(pUnit, &tDamage, nSkill, nLevel);
        }
        sub_00000001403955A0(pGame, pUnit, pTarget, &tDamage, 0, pSkillsTxt->nHitClass);
        sub_0000000140449360(pGame, pUnit, &tDamage);
    }
    sub_000000014039BF90(pGame, pUnit, pTarget, &tDamage, 0x80);
}
