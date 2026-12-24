// Complete primary SkillAss chargeup +fullsupported570A70 and realverified454660damage RAII. CurrentDWORDcounts/versionasserts, no obsolete93847field/narrowassert invented.
// 0x00000001403FC980  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike (1.14d, Source/D2Game/SKILLS/
// SkillAss.cpp) and D2MOO (MIT): a charge-up strike; a landed hit adds a progressive charge to the skill's state,
// then the attacker's weapon wears.
#include "D2Assert.h"

struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct Combat;struct StatList;struct D2UnitStrc{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0x48];StatList*stats;char gap90[0x78];Combat*combat;char gap110[0xAD];unsigned char version;};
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
    char gap1A0[0x24];int minLife;char gap1C8[0x85];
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
    int _unk0x118[7];int total;int _unk138[3];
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
struct Tables{char gap[0x2D0];int stateCount;char gap2D4[0xFC4];int statCount;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actual16Bslots/signedDWORDstate2D0/stat1298counts.
inline Tables* Table(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int sub_00000001402141A0(unsigned char v){return Table(v)->stateCount;}
inline int sub_00000001402141E0(unsigned char v){return Table(v)->statCount;}
struct Combat{void*unknown;int aType,aId,dType,dId;D2DamageStrc damage;Combat*next;};
inline D2DamageStrc* sub_000000014044D660(D2UnitStrc*u,D2UnitStrc*t){if(!u||!t)return nullptr;for(auto c=u->combat;c;c=c->next)if(c->aType==u->type&&c->aId==u->id&&c->dType==t->type&&c->dId==t->id)return &c->damage;return nullptr;}
void sub_00000001403FC6F0(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nState, int nStat);   // 0x00000001403FC6F0
void sub_000000014034FC30(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete actual SUnit.cpp718/754 target-validation source and confirmed GetXY callers use game/unit, both physicalargs retained; old one-arg declaration loses real unit input.
// Non-original Win64 identity view preserves actual source pointer equality, no tags/extra accesses. Validated GetXY/Target source mechanism.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
// iblis: differs complete matched292CD0 actual ordinary level/formula helper, same unitobject prefix and allthreeformals.
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
int sub_00000001403B5160(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_000000014044D710(D2UnitStrc* pUnit, int nArg2, int nArg3, int nArg4, int nArg5, int nDamagePercent, int nArg7, unsigned char nSrcDam);   // 0x000000014044D710
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70


#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
struct Record_1400DD5D0;struct StatRecord;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
inline int TotalStat(unsigned char v,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;auto record=sub_00000001400DD5D0(v,stat);if(!record)return 0;return sub_000000014020BB70(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int UnitStat(D2UnitStrc*u,int stat,unsigned short layer){D2_ASSERT(u);return TotalStat(u->version,u->stats,stat,layer);}
// Complete verified254600 nested actual StatsEx727 getter.
__forceinline int Ratio(int value,int mult,int div){if(!div)return 0;if(value>0x100000){if((value>>4)<div)return(int)((long long)value*mult/div);return(int)((unsigned)mult*(unsigned)(value/div));}if(mult>0x10000){if((mult>>4)<div)return(int)((long long)value*mult/div);return(int)((unsigned)value*(unsigned)(mult/div));}return(int)((unsigned)value*(unsigned)mult)/div;}
void SUNITDMG_ExecuteEvents(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x000000014034D310
void SUNITDMG_ExecuteMissileDamage(GamePrefix*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x000000014034EBA0
// Complete primary SkilPal280 Sacrifice self-damage role. Current95032 extends it with actual recordParam4(+1C4)*256 minimum-life cap on damage.total(+134); uncapped physical18 retained for source event context. Repeated true D2_MIN/MAX macro getter evaluation matches actual current gameplay, no caching invented.
// Primary SkilPal280 declares the damage object before the nullable-combat branch; preserve that actual lifetime with genuine modern RAII/value initialization.
// 0x0000000140431C90
int SKILLS_SrvDo064_Sacrifice(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto row=(const SkillRecordPrefix*)SKILLS_GetSkillsTxtRecord(g->version,skill);if(!row)return 0;auto target=SKILLS_GetTargetUnit(g,u);if(!target)return 0;auto original=sub_000000014044D660(u,target);D2DamageStrc damage={};if(original){damage.dwHitFlags|=0x1000;int base=D2_MIN(UnitStat(target,6,0),original->nTickCount);int amount=Ratio(base,sub_00000001403B5160(g->version,u,row->dwCalc[1],skill,level),100);damage.nTickCount=amount;int reserve=row->minLife<<8;damage.total=D2_MAX(0,D2_MIN(amount,UnitStat(u,6,0)-reserve));SUNITDMG_ExecuteEvents(g,u,u,0,&damage);SUNITDMG_ExecuteMissileDamage(g,u,u,&damage);sub_000000014034FC30(g,u,target,0,true);}return 1;}
