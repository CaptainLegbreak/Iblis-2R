// Current source-known hostility call retains observed fourthbool=true (modern added mode; original parameter identity not asserted), no specialized/dropped formal.
// Complete supported558590/currentprimaryStart7Impale; actual ordinary dependencies remain opaque, no networkbody work. ExactJab Damage/TargetWord kit reused.
// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// 0x0000000140421100  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;};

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
    char gap1A0[0x38];int n1D8;char gap1DC[0x71];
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



void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete ordinary caller passes gameRCX/unitRDX before target read; older one-slot declaration cannot represent observed two-slot ABI. Return unused, opaque body unchanged.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
// iblis: differs same actual ordinary Unit pointer prefix as canonical Object_1401B5340; three argument widths/return unchanged.
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
int sub_000000014028D240(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs actual same Unit pointer prefix, calculator offset represented as unsigned32 bits; canonical signed int uses identical physical32 bits and full five-slot ABI.
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

inline int UNITS_GetUnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x00000001403D5DA0
struct Unit;
struct Damage_140369EF0;
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkill, int nLevel);   // 0x0000000140369EF0
void Drain(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30


void SetSkillSequence(D2UnitStrc*,int,int); // 0x000000014036A9E0
// iblis: differs same true ordinary Unit pointerprefix/physicalABI as canonical Object_1401B5340; all three argument widths unchanged.
// Source-known ordinary skill-delay/sequence update three-slot role, opaque unchanged.
void RefreshEvents(GamePrefix*,D2UnitStrc*,int,int); // 0x000000014032DF20
// iblis: differs same true Game/Unit pointerprefixes as canonical Game_140424070/Object_1401B5340; full four physicalargs unchanged.
int Hostile(GamePrefix*,D2UnitStrc*,D2UnitStrc*,bool); // 0x000000014032E420
// iblis: differs same true ordinary Game/Unit prefixes as canonical Game/Unit views; physicalfour-slot signature including observed fourthbool unchanged.
// Complete supported558590/primaryImpale caller establishes actual eventrefresh and ordinary hostility roles, fullformals kept.
int DamageBonus(D2UnitStrc*,int,D2UnitStrc*,int,int,int,int,unsigned char); // 0x0000000140349960
void* Weapon(void*); // 0x000000014023B720
int HasDurability(D2UnitStrc*); // 0x000000014022BB30
// iblis: differs same actual ordinary Unit pointerprefix as canonical Unit definition; one pointer argument/int result unchanged.
void DamageImpaleWeapon(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014041FE20
// Ordinary durability/quantity adjustment role from complete primary caller, five actualargs. Opaque unchanged: no packet/update or downstream body work.
inline int SKILLS_GetSkillsTxt1D8(unsigned char v,int skill){auto row=static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(v,skill));if(!row)return 0;return row->n1D8;}
// 0x00000001404200A0
int SKILLS_SrvSt07_Impale(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = static_cast<D2SkillsTxt*>(SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    SetSkillSequence(pUnit, SKILLS_GetSkillsTxt1D8(pGame->version, nSkillId), nSkillId);
    RefreshEvents(pGame, pUnit, 0, 0);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !Hostile(pGame, pUnit, pTarget, true))
    {
        return 1;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(1u)) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        const int nDamagePercent = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        damage.nTickCount = DamageBonus(pUnit, 1, 0, 0, 0, nDamagePercent, 0, pSkillsTxtRecord->nHitClass);
        if (pSkillsTxtRecord->nEType > 0)
        {
            damage.dwConvPct = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
            if (damage.dwConvPct > 0)
            {
                damage.nConvType = pSkillsTxtRecord->nEType;
            }
        }

        sub_0000000140369EF0((Unit*)pUnit, (Damage_140369EF0*)&damage, nSkillId, nSkillLevel);
        damage.dwHitFlags = 1;

        D2UnitStrc* pItem = static_cast<D2UnitStrc*>(Weapon(pUnit));
        if (pItem && HasDurability(pItem))
        {
            const int nChance = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
            const int nAmount = sub_000000014028D240(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
            DamageImpaleWeapon(pGame, pUnit, pItem, nChance, nAmount);
        }
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);

    return 1;
}
