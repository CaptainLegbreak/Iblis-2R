// 0x000000014042FEB0  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo001_Attack_LeftHandSwing (1.14d, Source/D2Game/SKILLS/Skills.cpp) and D2MOO
// (MIT), with the damage record of the verified D2R strikes (0x140565240): a bow or throwing weapon fires its missile;
// otherwise a melee hit with the progressive charges' bonuses, then either the charge release or, under state 39,
// the durability drain through the hit frame. D2R also refreshes a player's quantity after the hit.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x15C];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    char _unk0x18C[0x4];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0xAD];
    unsigned char nHitClass;                         // +0x24D
    char _unk0x24E[0x36];
    unsigned char nEType;                            // +0x284
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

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

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[8];
    DamageList damageList;
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* sub_00000001404242B0(D2UnitStrc* pUnit);   // 0x00000001404242B0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit);   // 0x0000000140372C90
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490
int sub_000000014033B290(D2UnitStrc* pUnit, int* pSkillLevel);   // 0x000000014033B290
int sub_000000014033F160(int nMissileId);   // 0x000000014033F160
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x00000001404333F0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_00000001404285D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404285D0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
void sub_000000014056D050(D2GameStrc* pGame, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x000000014056D050
void sub_000000014044C030(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x000000014044C030
void sub_000000014056CBE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x000000014056CBE0
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, int nStateMask);   // 0x0000000140336280
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
D2DamageStrc* sub_000000014044D660(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014044D660
void sub_000000014056C3E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2DamageStrc* pDamage);   // 0x000000014056C3E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014042BCB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042BCB0

inline int SKILLS_DrainTargetDurability(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}

// 0x000000014042FEB0
int SKILLS_SrvDo001_Attack_LeftHandSwing(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);

    D2UnitStrc* pWeapon = sub_00000001404242B0(pUnit);
    if (pWeapon && ITEMS_GetPrimaryType(pWeapon) == 38)
    {
        return 0;
    }

    if (sub_00000001403B7490(pUnit))
    {
        const int nMissileId = sub_000000014033B290(pUnit, &nSkillLevel);
        const int nFlag = sub_000000014033F160(nMissileId);
        const int nCastId = GetUnitCastId(pUnit);
        sub_00000001404333F0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, nCastId, 0, 0, 0, 0, nFlag != 0);
        return 1;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        sub_00000001404285D0(pGame, pUnit);
        return 0;
    }

    bool bAlwaysHit = false;
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (pSkillsTxtRecord)
    {
        bAlwaysHit = (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(gdwBitMasks[0])) != 0;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, STATLIST_UnitGetStatValue(pUnit, 0x145, 0), bAlwaysHit, 0);
    damage.dwHitFlags |= 2;
    sub_000000014056D050(pGame, pUnit, &damage);
    sub_000000014044C030(pGame, pUnit, pTarget, &damage, 0, 0x80);
    sub_000000014056CBE0(pGame, pUnit, &damage);
    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);

    if (STATES_CheckStateMaskOnUnit(pUnit, 39))
    {
        return SKILLS_DrainTargetDurability(pGame, pUnit);
    }

    D2DamageStrc* pDamage = sub_000000014044D660(pUnit, pTarget);
    if (pDamage)
    {
        sub_000000014056C3E0(pGame, pUnit, nSkillId, pDamage);
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    if (UNITS_GetUnitType(pUnit) == 0)
    {
        sub_000000014042BCB0(pGame, pUnit);
    }

    return 1;
}
