#include "D2Assert.h"
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct Stats;struct D2SkillStrc{char gap[0x24];int nParam1;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;char gap40[0x48];Stats*stats;char gap90[0x70];SkillList*skills;char gap108[0xb5];unsigned char version;};struct D2GameStrc{char gap[0x106];unsigned char nDataSet;};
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
    char tail24E[0x36];unsigned char nEType;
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
    int dwFireDamage,dwBurnDamage,dwBurnLen,dwLtngDamage,dwMagDamage,dwColdDamage,dwPoisDamage,dwPoisLen;
    DamageList damageList;
    int dwColdLen;int _unk0x11C[10];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");



void* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x000000014006CD90
void Validate(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs source-proven two actual gameplay validation inputs.
int SKILLS_GetToHitFactor(D2UnitStrc*,int,int); // 0x0000000140292CD0
unsigned short SUNITDMG_GetResultFlags(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,bool,int); // 0x000000014039BD10
int sub_000000014044D710(D2UnitStrc*,int,int,int,int,int,int,unsigned char); // 0x0000000140394F40
int SKILLS_RollWeaponPhysicalDamage(D2UnitStrc*); // 0x0000000140480940
int sub_00000001403B5160(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs actual ordinary caster/formula bits, fullfive inputs.
int sub_0000000140337DA0(unsigned char,D2UnitStrc*,int,int,int); // 0x0000000140293A70
// Full actual primary unused legacy flag retained asfifthslot with leading dataset; not inferreddeleted.
void SUNITDMG_AllocCombat(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*,unsigned char); // 0x000000014039BF90
struct Record;struct StatRecord;
Record* Row(unsigned char,int); // 0x00000001400F94C0
int Total(Stats*,int,StatRecord*); // 0x0000000140250F10
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int id,unsigned short layer){if(!u||!u->stats)return 0;auto r=Row(u->version,id);if(!r)return 0;return Total(u->stats,(id<<16)+layer,(StatRecord*)r);}
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;auto target=p?p->target:nullptr;return target!=u?target:nullptr;}
// Labelled non-original Win64 pointer identity view, no tags/extra accesses.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor)
    {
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
    return 0;
}


// Complete SkillDruid902 FeralRage startup; verified Damage180RAII and actual usedskill/target boundaries.
// 0x0000000140467A50
int SKILLS_SrvSt56_FeralRage_Maul(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto r=(const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(g->nDataSet,skill);if(!r)return 0;auto used=UNITS_GetUsedSkill(u);if(!used)return 0;auto t=SKILLS_GetTargetUnit(g,u);if(!t)return 0;D2DamageStrc damage={};damage.wResultFlags=SUNITDMG_GetResultFlags(g,u,t,SKILLS_GetToHitFactor(u,skill,level),(r->nFlags29&1)!=0,0);if(damage.wResultFlags&1){if(r->nEType>0){damage.dwConvPct=sub_00000001403B5160(g->nDataSet,u,r->dwCalc[3],skill,level);if(damage.dwConvPct>0)damage.nConvType=r->nEType;}damage.dwEnDmgPct=sub_00000001403B5160(g->nDataSet,u,r->dwCalc[0],skill,level);}unsigned char src=r->nHitClass;if(!src)src=128;SUNITDMG_AllocCombat(g,u,t,&damage,src);if(damage.wResultFlags&1)used->nParam1=1;else used->nParam1=0;return 1;}
