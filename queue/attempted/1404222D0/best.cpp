// Full supported5568E0/primarySkillAma13, current actual damage RAII kit from exactJab711.
// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// 0x0000000140421100  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2SkillStrc{char gap[0x24];int nParam1;char gap28[4];int nTargetType,nTargetGUID;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct D2UnitStrc{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0xc0];SkillList*skills;};

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x166];
    unsigned int dwCalc[4];                          // +0x190
    char gap1a0[0x1c];int dwParam2;char gap1c0[0x8d];
    unsigned char nHitClass;                         // +0x24D
    char _unk0x24E[0x36];
    unsigned char nEType;                            // +0x284
};

struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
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
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;
            int dwFrzLen;
            int _unk0x120[9];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");



void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x0000000140067390
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete ordinary caller passes gameRCX/unitRDX before target read; older one-slot declaration cannot represent observed two-slot ABI. Return unused, opaque body unchanged.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
// iblis: differs same actual ordinary Unit pointer prefix as canonical Object_1401B5340; three argument widths/return unchanged.
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
int sub_000000014028D240(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs actual same Unit pointer prefix, calculator offset represented as unsigned32 bits; canonical signed int uses identical physical32 bits and full five-slot ABI.
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70

inline int UNITS_GetUnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x00000001403D5DA0
void sub_0000000140369EF0(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0
void sub_000000014034FC30(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30


inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);if(u)return u->id;return -1;}
int sub_000000014023BB60(D2UnitStrc*); // 0x000000014023BB60
// Actual ordinary melee weapon range role from complete SkillAma caller.
inline int sub_MeleeSearchRange(D2UnitStrc*u){return sub_000000014023BB60(u)+4;}
D2UnitStrc* SUNIT_GetServerUnit(GamePrefix*,int,int); // 0x000000014032BC80
int sub_000000014023C6E0(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014023C6E0
// Actual source IsInMeleeRange caller role and four physical arguments, opaque unchanged.
D2UnitStrc* sub_00000001403625B0(GamePrefix*,D2UnitStrc*,int,int,int,int,int,void*); // 0x00000001403625B0
// Complete primary/source target-search eight-slot role, no body reconstruction.
int sub_000000014024EE60(D2UnitStrc*,int); // 0x000000014024EE60
// iblis: differs actual same proven animation unit pointer prefix as canonical Object_14024EE60; int index/result unchanged.
void D2GAME_SKILLS_RewindSkillEx(GamePrefix*,D2UnitStrc*,int); // 0x000000014032DCA0
inline int SKILLS_GetSkillParam2(unsigned char v,int skill){auto r=static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(v,skill));if(!r)return 0;return r->dwParam2;}
// 0x00000001404222D0
int SKILLS_SrvDo013_Fend_Zeal_Fury(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nAuraRange = sub_MeleeSearchRange(pUnit);
    const int nTargetGUID = pSkill->nTargetGUID;
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, nTargetGUID);
    const int nReach = (pUnit->type==1?3:1);
    if (!pTarget || !sub_000000014023C6E0(pUnit, pTarget, nReach, 0))
    {
        pTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }
    }

    D2DamageStrc damage;
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(1u)) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        damage.dwEnDmgPct = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (pSkillsTxtRecord->nEType > 0)
        {
            damage.dwConvPct = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
            if (damage.dwConvPct > 0)
            {
                damage.nConvType = pSkillsTxtRecord->nEType;
            }

            sub_0000000140369EF0(pUnit, &damage, nSkillId, nSkillLevel);
        }
    }

    unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!nSrcDam)
    {
        nSrcDam = 0x80;
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, nSrcDam);
    sub_000000014034FC30(pGame, pUnit, pTarget, 0, true);

    if (UNITS_GetUsedSkill(pUnit) && --pSkill->nParam1 > 0)
    {
        D2UnitStrc* pNextTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nAuraRange, 0x20003, UNITS_GetUnitId(pTarget, __FILE__, __LINE__), nullptr);
        if (pNextTarget)
        {
            pSkill->nTargetType = UNITS_GetUnitType(pNextTarget);
            pSkill->nTargetGUID = UNITS_GetUnitId(pNextTarget, __FILE__, __LINE__);
            const int nFrames = sub_000000014024EE60(pUnit, 0);
            D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, nFrames * (100 - SKILLS_GetSkillParam2(pGame->version, nSkillId)) / 100);
        }
    }

    return 0;
}
