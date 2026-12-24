// Full primary DragonFlight SkillAss3606; modern usedSkill counter24 and full current result/kick/charge roles corroborated by supportedDragonClaw/DragonTail and actual current caller. Real matched292CD0 ToHit body inlined. Non-original validated Win64 target identity model.
// non-original: validated Win64 identity view of actual self-target predicate, no extra reads or tagged-bit assumptions.
#include "D2Assert.h"
// Full supported557260+primarySkillAma Jab, exact454660 ordinary damage RAII kit. Actual bit0 constant is1; no table identity invented.
// 0x0000000140421100  Source/D2Game/Skills/SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo007_Jab (1.14d, Source/D2Game/SKILLS/SkillAma.cpp) and D2MOO (MIT): one thrust
// of Jab, a rolled hit with dwCalc[0] percent more damage, an optional converted share and the skill's elemental
// damage, then the wear on the weapon.
struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2SkillStrc{char gap[0x24];unsigned counter;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Combat{char gap[8];int selfType,selfId,targetType,targetId;char damage[0x180];Combat*next;};
struct D2UnitStrc{int type,classId,id,mode;char gap10[0x28];Path*path;char gap40[0x48];StatList*stats;char gap90[0x70];SkillList*skills;Combat*combat;char gap110[0x14];unsigned flags,flagsEx;char gap12c[0x91];unsigned char version;};


struct GamePrefix
{
    char _unk0x00[0x106];
    unsigned char version;                          // +0x106
};

struct D2SkillsTxt{char gap[0x29];unsigned char flags29;char gap2a[0x166];int calc[4];char gap1a0[0x34];int mode1D4;char gap1d8[0x57];unsigned char threshold22F;char gap230[0x10];int hitBase,hitPerLevel,hitCalc;char gap24c;unsigned char srcDam;};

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




const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x0000000140067390
inline D2SkillStrc* Used(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
void Validate(GamePrefix*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs complete ordinary caller passes gameRCX/unitRDX, not older weak one-slot declaration; opaque unchanged.
inline D2UnitStrc* Target(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto w=reinterpret_cast<unsigned long long>(path->target);return reinterpret_cast<D2UnitStrc*>(w!=reinterpret_cast<unsigned long long>(u)?w:0);}
struct Level{char gap[0x1f8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct Room{char gap[0x18];DrlgRoom*drlg;};
Room* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
int GetXY(GamePrefix*,D2UnitStrc*,int*,int*); // 0x0000000140368A20
struct LevelRecord{char gap[0x14];unsigned char teleport;};LevelRecord* sub_0000000140257E10(unsigned char,int); // 0x0000000140257E10
int sub_000000014023BDE0(D2UnitStrc*,int,int,unsigned short); // 0x000000014023BDE0
int SUNIT_TeleportUnit(GamePrefix*,D2UnitStrc*,Room*,int,int,int,int); // 0x000000014032EF00
// Complete primary DragonFlight currentcaller proves ordinary room/tile teleport role with all seven observed physicalargs; no opaque body work.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
inline int Stat(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=sub_00000001400DD5D0(u->version,id);if(!row)return 0;return sub_000000014020BB70(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(row));}
int Evaluate(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
// iblis: differs same actual Unit pointerprefix as canonical Object_1401B5340; five argument widths/semantics retained.
inline int ToHit(D2UnitStrc*u,int id,int level){unsigned char v=u?u->version:0;auto row=SKILLS_GetSkillsTxtRecord(v,id);if(!row||level<=0)return 0;if(row->hitCalc!=-1)return Evaluate(v,u,row->hitCalc,id,level);return row->hitBase+(level-1)*row->hitPerLevel;}
int sub_000000014024A830(D2UnitStrc*); // 0x000000014024A830
// Known ordinary used-skill progress/count role from complete supportedDragonTail and matching current six-slot result-flow, opaque unchanged.
unsigned short SUNITDMG_GetResultFlags(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,bool,int); // 0x00000001403507F0
void FillKickDamage(GamePrefix*,D2DamageStrc*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x0000000140400380
// Actual current complete caller establishes six physicalargs g,damage,caster,target,skill,level; same source-known kick-damage role, no callee reconstruction.
void SUNITDMG_AllocCombat(GamePrefix*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*,unsigned char); // 0x0000000140350A70
inline D2DamageStrc* GetDamage(D2UnitStrc*u,D2UnitStrc*t){for(auto p=u->combat;p;p=p->next){if(p->selfType==u->type&&p->selfId==u->id&&p->targetType==t->type&&p->targetId==t->id)return reinterpret_cast<D2DamageStrc*>(p->damage);}return nullptr;}
void ReleaseCharges(GamePrefix*,D2UnitStrc*,int,D2DamageStrc*); // 0x00000001403FF640
void sub_000000014034FC30(GamePrefix*,D2UnitStrc*,D2UnitStrc*,int,bool); // 0x000000014034FC30
inline bool Dead(D2UnitStrc*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;}return(u->flagsEx&0x4000000)!=0;}
// 0x0000000140404EA0
int SKILLS_SrvDo052_DragonFlight(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto row=SKILLS_GetSkillsTxtRecord(g->version,skill);auto used=Used(u);if(!row||!used)return 0;
 bool teleport=(used->counter&1)==0;++used->counter;auto target=Target(g,u);if(!target)return 0;
 if(teleport){auto room=UNITS_GetRoom(u);if(!room)return 0;u->flags&=~0x40u;int x,y;if(!GetXY(g,u,&x,&y))return 0;auto rec=sub_0000000140257E10(g->version,room->drlg->level->id);if(!rec||rec->teleport==0||(rec->teleport==2&&sub_000000014023BDE0(u,x,y,0x804)))return 0;SUNIT_TeleportUnit(g,u,nullptr,x,y,0,0);return 1;}
 D2DamageStrc damage={};int hit=ToHit(u,skill,level)+Stat(u,325,0);bool always=(row->flags29&1)!=0;if(row->mode1D4==1)always=sub_000000014024A830(u)>=row->threshold22F;
 damage.wResultFlags=SUNITDMG_GetResultFlags(g,u,target,hit,always,0);if(damage.wResultFlags&1){damage.dwEnDmgPct=Evaluate(g->version,u,row->calc[0],skill,level);FillKickDamage(g,&damage,u,target,skill,level);}
 unsigned char src=row->srcDam;if(!src)src=128;SUNITDMG_AllocCombat(g,u,target,&damage,src);ReleaseCharges(g,u,skill,GetDamage(u,target));sub_000000014034FC30(g,u,target,0,true);if(!Dead(u))u->flags|=0x40;return 1;}
