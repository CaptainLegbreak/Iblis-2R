// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// Source/D2Game/Skills/SkillDruid_005D1080.cpp, Start60 SuckBlood
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;};

struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt{char gap[0x29];unsigned char nFlags29;char rest[0x15c];unsigned short result;unsigned hitFlags;int hitClass;unsigned dwCalc[4];};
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
    int _unk0x118[2];int life,mana;int _unk0x128[7];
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
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete ordinary caller passes gameRCX/unitRDX before target read; older one-slot declaration cannot represent observed two-slot ABI. Return unused, opaque body unchanged.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
// iblis: differs same actual ordinary Unit pointer prefix as canonical Object_1402019A0; three argument widths/return unchanged.
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs actual same Unit pointer prefix, calculator offset represented as unsigned32 bits; canonical signed int uses identical physical32 bits and full five-slot ABI.
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

void sub_00000001403B5C20(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}


int MinPhys(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140292F40
int MaxPhys(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140293180
int Bonus(D2UnitStrc*,int,D2UnitStrc*,int,int,int,int,unsigned char); // 0x0000000140394F40
// Complete source Skills.cpp4118 + SUnitDmg.cpp3324; modern caller supplies dataset from Game for the expanded roller.
__forceinline void Result(GamePrefix*g,D2UnitStrc*u,D2UnitStrc*t,const D2SkillsTxt*r,int skill,int level,D2DamageStrc*d){if(!(r->result&1)){d->wResultFlags=SUNITDMG_GetResultFlags(g,u,t,SKILLS_GetToHitFactor(u,skill,level),(r->nFlags29&1)!=0,0);if(d->wResultFlags&1)d->wResultFlags|=r->result;}else d->wResultFlags=r->result;}
__forceinline void Roll(GamePrefix*g,D2UnitStrc*u,D2UnitStrc*t,int skill,int level,D2DamageStrc*d){if(SKILLS_GetSkillsTxtRecord(g->version,skill)){int lo=MinPhys(g->version,u,skill,level,0);int hi=MaxPhys(g->version,u,skill,level,0);d->nTickCount=Bonus(u,0,nullptr,lo,hi,0,0,128);sub_00000001403B5C20(u,d,skill,level);}}
// 0x0000000140462520
int SKILLS_SrvSt60_SuckBlood(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto r=(const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(g->version,skill);if(!r)return 0;auto t=SKILLS_GetTargetUnit(g,u);if(!t)return 0;D2DamageStrc damage{};Result(g,u,t,r,skill,level,&damage);if(damage.wResultFlags&1){damage.dwHitFlags|=2;damage.dwHitFlags|=r->hitFlags;if(r->hitClass)damage.nEffectParam=r->hitClass;Roll(g,u,t,skill,level,&damage);int percent=sub_00000001402C1610(g->version,u,r->dwCalc[0],skill,level);damage.nTickCount+=DATATBLS_ApplyRatio(damage.nTickCount,percent,100);int life=sub_00000001402C1610(g->version,u,r->dwCalc[1],skill,level);int mana=sub_00000001402C1610(g->version,u,r->dwCalc[2],skill,level);damage.life+=life;damage.mana+=mana;SUNITDMG_AllocCombat(g,u,t,&damage,128);}return 1;}

