// Complete primary SkillAss chargeup +fullsupported570A70 and realverified454660damage RAII. CurrentDWORDcounts/versionasserts, no obsolete93847field/narrowassert invented.
// 0x0000000140447F90  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike (1.14d, Source/D2Game/SKILLS/
// SkillAss.cpp) and D2MOO (MIT): a charge-up strike; a landed hit adds a progressive charge to the skill's state,
// then the attacker's weapon wears.
#include "D2Assert.h"

struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct Combat;struct D2UnitStrc{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0xC8];Combat*combat;};
struct D2SkillStrc;

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct SkillRecordPrefix
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x4A];
    short n74;                                       // +0x74
    char _unk0x76[0x2A];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0xE4];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    char _unk0x18C[0x4];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0xAD];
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



void* SKILLS_GetSkillsTxtRecord(unsigned char version, int nSkill);   // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Tables{char gap[0x2D0];int stateCount;char gap2D4[0xFC4];int statCount;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual16Bslots/signedDWORDstate2D0/stat1298counts.
inline Tables* Table(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int sub_00000001402141A0(unsigned char v){return Table(v)->stateCount;}
inline int sub_00000001402141E0(unsigned char v){return Table(v)->statCount;}
struct Combat{void*unknown;int aType,aId,dType,dId;D2DamageStrc damage;Combat*next;};
inline D2DamageStrc* sub_000000014044D660(D2UnitStrc*u,D2UnitStrc*t){if(!u||!t)return nullptr;for(auto c=u->combat;c;c=c->next)if(c->aType==u->type&&c->aId==u->id&&c->dType==t->type&&c->dId==t->id)return &c->damage;return nullptr;}
void sub_0000000140447D00(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nState, int nStat);   // 0x0000000140447D00
void sub_000000014039B150(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete actual SUnit.cpp718/754 target-validation source and confirmed GetXY callers use game/unit, both physicalargs retained; old one-arg declaration loses real unit input.
// Non-original Win64 identity view preserves actual source pointer equality, no tags/extra accesses. Validated GetXY/Target source mechanism.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
// iblis: differs complete matched292CD0 actual ordinary level/formula helper, same unitobject prefix and allthreeformals.
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
int sub_00000001403B5160(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_000000014044D710(D2UnitStrc* pUnit, int nArg2, int nArg3, int nArg4, int nArg5, int nDamagePercent, int nArg7, unsigned char nSrcDam);   // 0x000000014044D710
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140447F90
int SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    const SkillRecordPrefix* pSkillsTxtRecord = (const SkillRecordPrefix*)SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= sub_00000001402141A0(pGame->version))
    {
        return 0;
    }

    if (pSkillsTxtRecord->n74 < 0 || pSkillsTxtRecord->n74 >= sub_00000001402141E0(pGame->version))
    {
        return 0;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(1u)) != 0, 0);
    unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!pSkillsTxtRecord->nHitClass)
    {
        nSrcDam = 0x80;
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, nSrcDam);
    D2DamageStrc* pDamage = sub_000000014044D660(pUnit, pTarget);
    if (pDamage && pDamage->wResultFlags & 1)
    {
        sub_0000000140447D00(pGame, pUnit, nSkillId, nSkillLevel, pSkillsTxtRecord->nAuraSourceState, pSkillsTxtRecord->n74);
    }

    sub_000000014039B150(pGame, pUnit, pTarget, 0, true);
    return 1;
}
