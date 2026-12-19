#include "D2Assert.h"
extern "C" int memcmp(const void*,const void*,unsigned __int64);
#pragma intrinsic(memcmp)
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
struct StatRecord;struct Record_1400F94C0;struct Object_1402019A0;struct Record_1401B7560;
struct D2StatListStrc{char unknown[8];int ownerType,ownerGUID;};
struct D2UnitStrc{unsigned type;int classId;char u8[4];int mode;char u10[0x88-0x10];D2StatListStrc*stats;char u90[0x124-0x90];unsigned flags,flagsEx;unsigned context;char u130[0x1BD-0x130];unsigned char version;};
struct D2GameStrc{char unknown[0x106];unsigned char nDataSet;char unknown107[0x16C-0x107];unsigned contextCounter;};
struct D2SkillsTxt{char unknown[0xA2];short wAuraTargetState;char unknownA4[0x162-0xA4];short wOverlay162;char unknown164[0x186-0x164];unsigned short wResultFlags;unsigned dwHitFlags;int dwHitClass;int dwCalc[4];};
struct Tables{char unknown[0x2D0];int stateCount;char unknown2D4[0x1268-0x2D4];int overlayCount;};
struct Slot{Tables*tables;void*unused;};extern Slot g_tables[4]; // 0x1401E14C40
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_tables[v].tables->stateCount;}
inline int OverlayCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_tables[v].tables->overlayCount;}
inline int UNITS_GetUnitType(D2UnitStrc*u){return u?u->type:6;}
// Non-original: ordinary four-byte value-equality boundary preserves each source type predicate before range folding.
inline bool TypeIs(D2UnitStrc*u,int expected){const int value=UNITS_GetUnitType(u);return memcmp(&value,&expected,sizeof value)==0;}
// Actual SUnit.cpp IsDead body; D2R adds the flagsEx death predicate for other unit types.
inline int SUNIT_IsDead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
inline const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char v,int id){return reinterpret_cast<const D2SkillsTxt*>(GetSkills(v,id));}
int STATES_CheckState(D2UnitStrc*,int); // 0x14029D380
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*,int); // 0x140254A60
// iblis: differs physical stat-list prefix view, actual state-list object returned by canonical Entry_140254A60* definition.
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs ordinary game/unit source prefixes denote canonical Game/Unit objects.
int Formula(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
inline int Evaluate(unsigned char v,D2UnitStrc*u,int calc,int id,int level){return Formula(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
Record_1400F94C0* StatCost(unsigned char,int); // 0x1400F94C0
int FullStat(D2StatListStrc*,int,StatRecord*); // 0x140250F10
// iblis: differs actual StatList prefix view, canonical opaque StatList* same object.
inline int GetTotal(unsigned char v,D2StatListStrc*s,int stat,unsigned short layer){if(!s)return 0;auto record=StatCost(v,stat);if(!record)return 0;return FullStat(s,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;return GetTotal(u->version,u->stats,stat,layer);}
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc*); // 0x140256210
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x140254410
// iblis: differs actual submitted254410 establishes fourth ushort; older majority int declarations weak.
void UNITS_SetOverlay(void*,int); // 0x140281300
// Full primary SkillNec.cpp2453 LifeTap plus supported verified9384714055BCD0; callback ordinal5 independently corroborated by whole current flow.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }

    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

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
            int _unk24[2];
            int dwLtngDamage;
            int _unk30;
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



void sub_0000000140398940(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x140398940
void sub_000000014039A0C0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x14039A0C0

struct MonsterInfo{char unknown[0xC];int enabled;};
MonsterInfo* MonInfo(unsigned char,int,int); // 0x1402B5C00
inline int IsHireling(D2UnitStrc*u){if(u&&u->type==1){auto r=MonInfo(u->version,u->version!=1,u->classId);if(r)return r->enabled;}return 0;}
// non-original scope identity for the actual eighth DWORD context argument, used from the native Win64 stack slot.
struct IncomingHitContext{D2UnitStrc*unit;unsigned old;IncomingHitContext(D2UnitStrc*u,unsigned id):unit(u),old(u->context){u->context=id;}~IncomingHitContext(){unit->context=old;}};
// Primary SkillNec.cpp2319 Event04_ReflectPhysicalDamage; D2R adds calc[3] fixed damage and incoming per-hit context, and removes old special-case life-drain tail.
// 0x140460A80
int SKILLS_EventFunc04_ReflectPhysicalDamage(D2GameStrc*game,int event,D2UnitStrc*attacker,D2UnitStrc*target,D2DamageStrc*input,int skill,int level,unsigned context){
 if(!target||!attacker)return 0;
 if(!TypeIs(attacker,0)&&!TypeIs(attacker,1))return 0;
 if(SUNIT_IsDead(attacker)||!input)return 0;
 // non-original: one qualified read of the actual incoming skill-ID home at its observed lookup phase.
 skill=*static_cast<const volatile int*>(&skill);
 auto record=SKILLS_GetSkillsTxtRecord(game->nDataSet,skill);if(!record)return 0;
 if(level<0)level=1;
 if(record->wAuraTargetState<0||record->wAuraTargetState>=StateCount(game->nDataSet)||!STATES_CheckState(attacker,record->wAuraTargetState))return 0;
 auto list=STATLIST_GetStatListFromUnitAndState(attacker,record->wAuraTargetState);if(!list)return 0;
 auto owner=SUNIT_GetServerUnit(game,list->ownerType,list->ownerGUID);
 int reflected=0;
 if(input->nTickCount>0){
 if(attacker->type==0||IsHireling(attacker)){
 int percent;
 if(target->type==0)percent=Evaluate(game->nDataSet,owner,record->dwCalc[1],skill,level);
 else percent=Evaluate(game->nDataSet,owner,record->dwCalc[2],skill,level);
 reflected=DATATBLS_ApplyRatio(input->nTickCount,percent,100);
 }else{
 const int percent=Evaluate(game->nDataSet,owner,record->dwCalc[0],skill,level);
 reflected=DATATBLS_ApplyRatio(input->nTickCount,percent,100);
 }
 }
 reflected+=Evaluate(game->nDataSet,owner,record->dwCalc[3],skill,level)<<8;
 if(reflected<=0)return 0;
 D2DamageStrc damage;
 damage.nTickCount=reflected;
 damage.wResultFlags|=record->wResultFlags|0x20;
 damage.dwHitFlags|=record->dwHitFlags;
 damage.nEffectParam=record->dwHitClass;
 {IncomingHitContext scope(target,context);sub_0000000140398940(game,target,attacker,1,&damage);sub_000000014039A0C0(game,target,attacker,&damage);}
 return 1;
}
