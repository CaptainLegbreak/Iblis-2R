#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;char p107[0x170-0x107];int frame;};
struct MissilesTxt{char p0[0x46];short hit[4];char p4E[0x70-0x4E];int hitParam[3];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
// Literal primary int-return nullable Skill getter (Cmn Missile.cpp187).
// Non-original nested nullable getter phase, same actual field/int return, validated independently in siblingHit4/11/29.
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->level;}return 0;}
struct Skills{char p0[0x70];unsigned filter;char p74[0x84-0x74];int rangeCalc;char p88[0x190-0x88];int calc[4];};struct Record_1401B7560;struct Object_1402019A0;struct Skill;
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
int Evaluate(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
bool sub_00000001403ACF10(Game*,Object_1402019A0*,struct Skill*,int,int); // 0x1403ACF10
struct D2ActiveRoomStrc;struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
struct Location{D2ActiveRoomStrc*room;int x,y;};
using AuraCallback=int(*)(void*,Unit*);
// non-original physical retail entry model: the proven16B room/XY value is passed indirectly by Win64; source callback/payload/filter roles remain unchanged. Old outer file/line arguments are absent from this inner entry.
void Iterate(Game*,Unit*,Location,int,unsigned,AuraCallback,const void*,int, int nUnused8, int nUnused9); // 0x1403ACFE0
inline bool Delayed(Game*g,Unit*u,const Skills*s,int id,int level){return sub_00000001403ACF10(g,reinterpret_cast<Object_1402019A0*>(u),reinterpret_cast<struct Skill*>(const_cast<Skills*>(s)),id,level);}
struct DamageCallbackStorage;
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
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
inline void DamageCallbackStorage::Reset(){sub_000000014005F1C0((Tagged14005F1C0*)this);}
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

// Existing real physical scalar-range views; unlike value-initialized Cold, primitive ranges are uninitialized for this true default construction.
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
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
        };
        int aHead[0x10];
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
        int aTail[0x10];
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");
struct FistParams{Unit*owner;Unit*origin;Unit*target;int skill,level,castId,limit,missile;};static_assert(sizeof(FistParams)==48,"actual48B callback capture");
int FistCallback(void*,Unit*); // 0x1403FBF30
void FillDamage(Game*,Unit*,Unit*,Unit*,D2DamageStrc*); // 0x1403EFEE0
void sub_00000001403EFA90(void*,Unit*,Unit*); // 0x1403EFA90
// non-original explicit full physical call view. Complete primary+current caller sets fourthDamage in R9; established submitted declaration ignored that live incoming slot. Canonical declaration retained.
inline void ApplyDamageFlags(Game*g,Unit*u,Unit*t,D2DamageStrc*d){using Fn=void(*)(Game*,Unit*,Unit*,D2DamageStrc*);reinterpret_cast<Fn>(sub_00000001403EFA90)(g,u,t,d);}
// Optional current target cells: missing target-type is UNIT_INVALID6, missing GUID0. Same actual fields used by source30 and current full22.
inline int TargetId(Unit*u){if(u&&u->type==3&&u->missile){auto p=&u->missile->targetY;if(p)return *p;}return 0;}
inline int TargetType(Unit*u){if(u&&u->type==3&&u->missile){auto p=&u->missile->targetX;if(p)return *p;}return 6;}
// Full primary MissMode.cpp5664 +verified93847unpaired45F060, anchored srvhit22. Correct current5arg FillDamage then4arg ApplyDamageFlags call order.
// 0x00000001403FC120
int MISSMODE_SrvHit22_FistOfTheHeavensDelay(Game*g,Unit*u,Unit*target){auto record=MissileRecord(g,u);if(!record||record->hit[0]<0)return 1;auto owner=Owner(g,u);if(!owner)return 1;const int skill=Skill(u),level=Level(u);auto skills=reinterpret_cast<const Skills*>(GetSkills(g->version,skill));if(!skills)return 1;int id=TargetId(u);target=GetServerUnit(g,TargetType(u),id);if(!target)return 0;int x=X(u),y=Y(u);int range=record->hitParam[0];if(range<=0){range=Evaluate(g->version,reinterpret_cast<Object_1402019A0*>(owner),skills->rangeCalc,skill,level);if(range<1)range=1;}int limit=record->hitParam[1];if(limit<=0){limit=Evaluate(g->version,reinterpret_cast<Object_1402019A0*>(owner),skills->calc[3],skill,level);if(limit<1)limit=1;}D2DamageStrc damage;FillDamage(g,owner,u,target,&damage);ApplyDamageFlags(g,u,target,&damage);unsigned filter=skills->filter;if(!filter)filter=0xA683;// non-original aggregate construction of exactly the observed callback capture.
FistParams params={owner,u,target,skill,level,u->castId,limit,record->hit[0]};if(!sub_00000001403ACF10(g,reinterpret_cast<Object_1402019A0*>(owner),reinterpret_cast<struct Skill*>(const_cast<Skills*>(skills)),skill,level)){int previous=owner->castId;owner->castId=u->castId;Location location={UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(owner)),x,y};Iterate(g,owner,location,range,filter,FistCallback,&params,0, 0, 0);owner->castId=previous;}return 1;}
