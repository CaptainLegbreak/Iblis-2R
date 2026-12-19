// Actual SUnit754/Path1295 nullable getter boundary before self predicate; validated Win64 identity view only, no extra reads.
// Full supported571F40/primarySkillAss DragonTailStart, actualcurrentToHit fullbody +exactJab Damage/target source. Modern single-unit progress accessor role kept opaque with actualargumentflow.
// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// 0x000000014046C860  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct StatList;struct StatRecord;struct Record_1400F94C0;struct D2UnitStrc{int type;char gap4[0x34];Path*path;char gap40[0x48];StatList*stats;char gap90[0x12d];unsigned char version;};

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt{char gap0[0x29];unsigned char nFlags29;char gap2a[0x166];int dwCalc[4];char gap1a0[0x24];int n1C4;char gap1c8[0xc];int n1D4;char gap1d8[0x57];unsigned char n22F;char gap230[0x10];int hitBase,hitPerLevel,hitCalc;char gap24c;unsigned char nHitClass;char gap24e[0x36];unsigned char nEType;};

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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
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



void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x000000014006CD90
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete ordinary caller passes gameRCX/unitRDX before target read; older one-slot declaration cannot represent observed two-slot ABI. Return unused, opaque body unchanged.
inline D2UnitStrc* PATH_GetTargetUnit(Path*p){if(!p)return nullptr;return p->target;}
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto word=reinterpret_cast<unsigned long long>(PATH_GetTargetUnit(u->path));return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}


unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs actual same Unit pointer prefix, calculator offset represented as unsigned32 bits; canonical signed int uses identical physical32 bits and full five-slot ABI.
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90

inline int UNITS_GetUnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x000000014042DB70
void sub_00000001403B5C20(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
void sub_000000014039B150(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150


void SetSkillSequence(D2UnitStrc*,int,int); // 0x00000001403B6710
// iblis: differs same actualordinary Unit prefix as canonical Object_1402019A0, fullthree physicalargs retained.
void RefreshEvents(GamePrefix*,D2UnitStrc*,int,int); // 0x0000000140379610
// iblis: differs same actual Game/Unit prefixes as canonical Game_14046F800/Object_1402019A0, fullfour physicalargs retained.
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto rec=sub_00000001400F94C0(u->version,id);if(!rec)return 0;return sub_0000000140250F10(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(rec));}
__forceinline int SKILLS_GetToHitFactor(D2UnitStrc*u,int skill,int level){unsigned char v=u?u->version:0;auto rec=static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(v,skill));if(!rec||level<=0)return 0;if(rec->hitCalc!=-1)return sub_00000001402C1610(v,u,rec->hitCalc,skill,level);return rec->hitBase+(level-1)*rec->hitPerLevel;}
// Complete independently matched292CD0 ordinary ToHit body above, genuinely inlined in this target, no marker/rework/clobber claims.
int GetProgress(D2UnitStrc*); // 0x0000000140291880
// Source-known current used-skill progress role from complete supportedDragonTail caller, actual currentone-pointer entry; body/clobbers opaque unchanged.
void FillKickDamage(GamePrefix*,D2DamageStrc*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014044B990
inline int SKILLS_GetSkillsTxt1C4(unsigned char v,int skill){auto rec=static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(v,skill));if(!rec)return 0;return rec->n1C4;}
// 0x000000014044EF50
int SKILLS_SrvSt27_DragonTail(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    SetSkillSequence(pUnit, SKILLS_GetSkillsTxt1C4(pGame->version, nSkillId), nSkillId);
    RefreshEvents(pGame, pUnit, 0, 0);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    const int nToHit = SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel) + STATLIST_UnitGetStatValue(pUnit, 0x145, 0);
    bool bAlwaysHit = (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(1u)) != 0;
    if (pSkillsTxtRecord->n1D4 == 1)
    {
        bAlwaysHit = GetProgress(pUnit) >= pSkillsTxtRecord->n22F;
    }

    D2DamageStrc damage;
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, nToHit, bAlwaysHit, 0);
    if (damage.wResultFlags & 1)
    {
        FillKickDamage(pGame, &damage, pUnit, pTarget, nSkillId, nSkillLevel);

        unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
        if (!nSrcDam)
        {
            nSrcDam = 0x80;
        }

        SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, nSrcDam);
    }

    return 1;
}
