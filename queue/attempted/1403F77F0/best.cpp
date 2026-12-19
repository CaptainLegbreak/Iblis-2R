// non-original: construct the real optional payload from its ordinary24B value plus engagement state; originaltemplateidentity notclaimed.
// Known ordinary missile srvdo table14164D980 source group14/15/16, full Codex MissMode.cpp.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
struct Record_1400DD730{char gap0[0x30];short srvDmg;char gap32[0x14];short hitSub[4];char gap4e[0x22];int hitParam[3];char gap7c[0x54];unsigned hitFlags;unsigned short resultFlags;char gapd6[0xda];unsigned char trigger,triggerType;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actualfullsubmitted3772D0 definition proves typedgame/pointerresult; older weakvoiddecls contradicted bycomplete definition.
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->skill;}return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->level;}return 0;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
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




struct Record_1401B7560{char gap[0x190];unsigned calc0;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs same canonical skills-record prefix, actualcalc0offset190 inverified2ECrecord.
int sub_00000001402C1610(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
int sub_00000001403F07E0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x00000001403F07E0
// Actual complete primary005A8C70GetDamageValue role/4args, opaque body.
struct Payload{unsigned context,detail;D2UnitStrc* owner;int skill;};
static_assert(sizeof(Payload)==24,"actual observed optionalpayload");
// non-original: ordinary optional24B payload model with engagementbyte18; originaltemplateidentity unknown.
struct SourceOptional{Payload value;bool engaged;SourceOptional(const Payload&s,bool hasValue):engaged(hasValue){if(engaged)value=s;}};
int sub_00000001403AD930(D2GameStrc*,D2UnitStrc*,int,int,int,void*,int,SourceOptional*); // 0x00000001403AD930
// iblis: differs same known8arg area-damage wrapper prototype fromactualcompletecaller andretained3AD930 source; physicaloptionalpayload24+flag view unchanged.
using MissileDmg=void(*)(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*);
extern MissileDmg const MissileDmgTable[31]; // 0x000000014164DDA0
// Actual ordinary sourceMISSMODE hit-handler missile-damage callback table, only addressreference/knownABI; no callbackbodyinspected.
// 0x00000001403F77F0
int sub_00000001403F77F0(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*target){auto rec=sub_00000001400DD730(g->version,ClassId(u));if(!rec)return 1;auto owner=SUNIT_GetOwner(g,u);if(!owner)return 1;int radius=rec->hitParam[0];if(radius<=0){int skill=MISSILE_GetSkill(u);int level=MISSILE_GetLevel(u);auto skills=sub_000000014006CD90(g->version,skill);if(!skills)return 1;radius=sub_00000001402C1610(g->version,owner,skills->calc0,skill,level);if(radius<1)radius=1;}int x=GetX(u);int y=GetY(u);D2DamageStrc damage;sub_00000001403F07E0(g,u,target,&damage);damage.dwHitFlags|=rec->hitFlags;damage.wResultFlags|=rec->resultFlags;damage._unk0x08[0]=MISSILE_GetSkill(u);int classId=(u&&u->type==3)?u->classId:0;auto damageRec=sub_00000001400DD730(g->version,classId);if(damageRec&&damageRec->srvDmg>0&&damageRec->srvDmg<=30)MissileDmgTable[damageRec->srvDmg](g,u,target,&damage);unsigned context=u->context;int flags=0;Payload payload;bool hasValue=false;if(rec->trigger){flags=0x88583;payload.context=context;payload.detail=rec->triggerType;payload.owner=owner;payload.skill=MISSILE_GetSkill(u);hasValue=true;}auto saved=owner->context;owner->context=context;SourceOptional arg(payload,hasValue);sub_00000001403AD930(g,owner,x,y,radius,&damage,flags,&arg);owner->context=saved;return 1;}
