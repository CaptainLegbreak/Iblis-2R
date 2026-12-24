#include "D2Assert.h"
// Full SkillMonst.cpp1929..2029 +Skills4118 damage flags. Modern crossing frames/velocity-lock/path fields from owned identified body.
struct StatList;struct StatRecord;struct D2UnitStrc;
struct Skill{char p0[0x14];unsigned flags;char p18[0x14];int targetType,targetId;};
struct SkillList{Skill*first;char p8[0x10];Skill*used;};
struct Path{char p0[0x40];D2UnitStrc*unit;unsigned flags;int step,type,oldType;char p58[0x48];int velocity;char pA4[4];int maxVelocity;char pAC[0x18];int directionOffset;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x28];Path*path;char p40[0xc];int seqFrame,seqFrameCopy;char p54[8];int currentFrame,previousFrame,frameCount;char p68[2];unsigned char actionFrame;char p6b[0x1d];StatList*stats;char p90[0x70];SkillList*skills;char p108[0xb5];unsigned char version;};
struct D2GameStrc{char p0[0x106];unsigned char version;};
struct SkillRow{char p0[0x29];unsigned char flags29;char p2a[0x15c];unsigned short result;unsigned hitFlags;int hitClass,calc0;char p194[0x24];int param[6];};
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

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
inline void DamageCallbackStorage::Reset(){sub_000000014005EF70((Tagged14005F1C0*)this);}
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
            pData = nullptr;
        }
    }
};

// Non-original physical scalar-range zero views retained from the complete supported Damage class.
// Layout independently corroborated by current exact3991D0 copy source; no helper rework.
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
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int _unk0x118;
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
SkillRow*Record(unsigned char,int); // 0x0000000140067390
StatRecord*FindRecord(unsigned char,int); // 0x00000001400DD5D0
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
int Formula(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
int CalcPath(Path*,D2UnitStrc*,int,int); // 0x0000000140224420
D2UnitStrc*ServerUnit(D2GameStrc*,int,int); // 0x000000014032BC80
int Melee(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014023C6E0
int ToHit(D2UnitStrc*,int,int); // 0x000000014024BD10
unsigned short GetResult(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,bool,int); // 0x00000001403507F0
void Physical(D2UnitStrc*,D2DamageStrc*,int,int); // 0x000000014036A060
void Element(D2UnitStrc*,D2DamageStrc*,int,int); // 0x0000000140369EF0
void Execute(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x000000014034D310
void MissileDamage(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x000000014034EBA0
__forceinline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
__forceinline int Stat(D2UnitStrc*u,int id){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=FindRecord(u->version,id);if(!row)return 0;return Total(list,id<<16,row);}
__forceinline void AnimationFrame(D2UnitStrc*u,int frame){D2_ASSERT(u);int next=(frame<<8)+(u->seqFrame&255);u->seqFrame=next;u->seqFrameCopy=next;}
__forceinline Path*DynamicPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
// Actual supplied modern ratio (28D5F0.cpp30): explicit unsigned wrapping products retained.
static __forceinline int Ratio(int nValue, int nMultiplier, int nDivisor)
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

__forceinline void SetVelocity(Path*p,int value){if(p){auto owner=p->unit;if(owner&&owner->skills){auto skill=owner->skills->used;if(skill&&(skill->flags&0x1000))return;}if(value!=p->velocity)p->step=15;p->velocity=value;p->maxVelocity=value;}}
__forceinline void SetAStar(Path*p){p->flags=(p->flags&0xfff819ffu)|0x1900;p->type=1;p->directionOffset=0;D2_ASSERT(p->oldType!=11);D2_ASSERT(p->oldType!=8);}
__forceinline void DamageFlags(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*t,SkillRow*r,int id,int level,D2DamageStrc*d){if(!(r->result&1)){d->wResultFlags=GetResult(g,u,t,ToHit(u,id,level),(r->flags29&1)!=0,0);if(d->wResultFlags&1)d->wResultFlags|=r->result;}else d->wResultFlags=r->result;}
// 0x000000014042EF60
int SKILLS_SrvDo103_DiabRun(D2GameStrc*g,D2UnitStrc*u,int id,int level){auto row=Record(g->version,id);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;if(skill->flags&2){skill->flags=0;u->frameCount=row->param[0]<<8;AnimationFrame(u,row->param[1]);return 1;}int previous=u->previousFrame>>8;if(previous<row->param[2]&&(u->currentFrame>>8)>=row->param[2]){auto path=DynamicPath(u);if(!path)return 0;int base=Formula(g->version,u,row->calc0,id,level)<<8;if(base<=256)base=256;int percent=Stat(u,67);SetVelocity(path,Ratio(base,percent,100));SetAStar(path);CalcPath(path,u,0,1);skill->flags=1;return 1;}if(previous<row->param[3]&&(u->currentFrame>>8)>=row->param[3]){u->frameCount=row->param[4]<<8;AnimationFrame(u,row->param[5]);return 1;}if(u->actionFrame==1){auto target=ServerUnit(g,skill->targetType,skill->targetId);if(target&&Melee(u,target,0,0)){u->actionFrame=0;D2DamageStrc damage;DamageFlags(g,u,target,row,id,level,&damage);if(damage.wResultFlags&1){damage.dwHitFlags=row->hitFlags|0x20;if(row->hitClass)damage.nEffectParam=row->hitClass;Physical(u,&damage,id,level);Element(u,&damage,id,level);Execute(g,u,target,1,&damage);if(!Stat(target,6))damage.wResultFlags|=2;MissileDamage(g,u,target,&damage);}}}return 1;}
