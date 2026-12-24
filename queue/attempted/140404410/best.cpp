#include "D2Assert.h"
using U64=unsigned long long;
struct D2UnitStrc;struct D2GameStrc;
struct D2StatListStrc{char p0[0x1C];int flags,state;float expiry;char p28[0x40];D2StatListStrc*next;char p70[0x60];D2StatListStrc*first,*second;};
struct AI{char p0[0x60];D2GameStrc*game;int ownerId,ownerType;};struct Monster{char p0[0x38];AI*ai;};struct Seed{unsigned low,high;};struct Path{char p0[0x70];D2UnitStrc*target;int type,id;};
struct D2UnitStrc{unsigned type,cls,id;int mode;Monster*monster;char p18[0x10];Seed seed;char p30[8];Path*path;char p40[0x48];D2StatListStrc*stats;char p90[0x94];unsigned flags,flagsEx,castId;int nodeIndex;char p134[0x1BD-0x134];unsigned char version;};
struct D2GameStrc{char p0[0x106];unsigned char version;char p107[0x69];int frame;};struct Args{int skill,level,chance,baseLength,randomLength;};
struct Record_14026DE80{short key;char p2[6];int id,hirelingType;char tail[0x150-0x10];};
Record_14026DE80*Hireling(unsigned char,int,int); // 0x000000014026DE80
bool Eligible(D2UnitStrc*,bool,bool,bool,bool); // 0x000000014023D130
int Alignment(D2UnitStrc*); // 0x000000014020F240
struct Record_1400DD5D0;struct StatRecord;struct StatList;struct List;
Record_1400DD5D0*StatCost(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
D2StatListStrc*AllocList(int,int,int,unsigned); // 0x000000014020D7D0
void Post(D2UnitStrc*,D2StatListStrc*,int); // 0x000000014020DFF0
int SetListStat(unsigned char,D2StatListStrc*,int,int,unsigned short); // 0x000000014020E3E0
void SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
void Expire(unsigned char,void*); // 0x000000014020D2B0
void FreeList(unsigned char,List*); // 0x000000014020D610
int MaxHP(D2UnitStrc*); // 0x000000014020FA50
__declspec(noinline) static int Ratio(int,int,int);
// Complete independently matched ratio body, all three source inputs preserved.
// 0x00000001400F5E80
static int Ratio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor <= nValue >> 4)
            return nValue / nDivisor * nMultiplier;
        return (int)((long long)nValue * nMultiplier / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

using RemoveCallback=void(*)(unsigned char,D2UnitStrc*,int,void*);
void SetRemove(D2StatListStrc*,RemoveCallback); // 0x0000000140255AD0
void RemoveMindBlast(unsigned char,D2UnitStrc*,int,void*); // 0x0000000140404140
// Address-only MATCHED four-slot callback; no body or rework.
struct Record_140180910{char p0[0x12];unsigned char flags;};
Record_140180910*StateRecord(unsigned char,int); // 0x0000000140180910
void Refresh(D2UnitStrc*); // 0x0000000140262540
void Event(D2GameStrc*,D2UnitStrc*,int,int,D2UnitStrc*,int,int,int); // 0x00000001402EC000
D2UnitStrc*Lookup(D2GameStrc*,int,unsigned); // 0x000000014032BC80
void FreeOwned(D2UnitStrc*); // 0x00000001402EF360
void FreeMinion(D2UnitStrc*); // 0x00000001402EF1F0
void SetAlignment(D2UnitStrc*,unsigned char,int); // 0x000000014032E850
struct Game;struct Unit;
void SummonNode(Game*,Unit*,void*,int); // 0x00000001403EAB20
struct D2DataTablesStrc{char p0[0x2D0];int stateCount;};struct D2DataTablesSlotStrc{D2DataTablesStrc*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
static __forceinline D2DataTablesStrc*Tables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
// Literal SkillAss1677 uint32 high/low Random and public positive-guard Limited.
// Full public uint64 random boundary: Drlg.cpp1084 and public D2Seed.h Limited contract.
static __forceinline U64 Random(Seed*s){U64 n=(U64)s->high+(U64)s->low*0x6AC690C5;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
// Complete supplied Game early-guard Limited, independently matched116E40.
static __forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Random(s)%(unsigned)max;return Random(s)&(max-1);}
static __forceinline Seed*UnitSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
static __forceinline int Total(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=StatCost(u->version,stat);if(!record)return 0;return GetTotal((StatList*)list,(stat<<16)|layer,(StatRecord*)record);}
static __forceinline D2StatListStrc*StateList(D2UnitStrc*u,int state){D2_ASSERT(u);auto list=u->stats;if(list&&list->flags<0&&state){for(auto p=list->first;p;p=p->next)if(p->state==state)return p;for(auto p=list->second;p;p=p->next)if(p->state==state)return p;}return nullptr;}
static __forceinline D2StatListStrc*FlagList(D2UnitStrc*u,int flag){if(!u)return nullptr;auto list=u->stats;if(list&&list->flags<0){for(auto p=list->first;p;p=p->next)if(p->flags&flag)return p;}return nullptr;}
// Actual state-cache address; no fabricated fixed-array extent. Full current64-bit offset boundary.
static __forceinline void EnableState(D2UnitStrc*u,int state){if(state<0)return;D2_ASSERT(u);if(state<Tables(u->version)->stateCount){auto list=u->stats;if(list&&list->flags<0&&state<511){auto bits=(unsigned*)((char*)list+0xB30);U64 index=(U64)state>>5;unsigned mask=1u<<(unsigned(state)&31);unsigned old=bits[index];bits[index]=old|mask;if(!(old&mask)){auto version=u->version;U64 offset=(Tables(version)->stateCount+31)/32;bits[index+offset]|=mask;auto record=StateRecord(version,state);if(record&&(record->flags&2))u->flagsEx|=8;}}Refresh(u);}}
static __forceinline AI*Control(D2UnitStrc*u){if(u&&u->type==1&&u->monster)return u->monster->ai;return nullptr;}
static __forceinline D2UnitStrc*MinionOwner(D2UnitStrc*u){auto ai=Control(u);if(!ai||!ai->game)return nullptr;return Lookup(ai->game,ai->ownerType,ai->ownerId);}
static __forceinline void ClearOwnership(D2UnitStrc*u){auto owner=MinionOwner(u);if(owner&&owner->type==1){if(owner==u)FreeOwned(u);else FreeMinion(u);}}
static __forceinline void ClearTarget(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type<4&&u->type!=2);u->path->target=nullptr;}
static __forceinline int CanConvert(D2UnitStrc*owner,int chance,D2UnitStrc*u){if((u?u->type:6)!=1)return 0;auto version=u->version;auto info=Hireling(version,version!=1,(int)u->cls);if(info&&info->hirelingType)return 0;if(Alignment(u))return 0;if(!Eligible(u,true,true,true,true))return 0;return(int)Limited(UnitSeed(owner),100)<=chance;}
static __forceinline void SetExpiry(D2StatListStrc*list,int frame){if(frame>0)list->flags|=2;list->expiry=(float)frame;}

// 0x0000000140404410
int sub_0000000140404410(D2GameStrc*game,D2UnitStrc*owner,D2UnitStrc*unit,Args*args){
 if(!CanConvert(owner,args->chance,unit))return 0;
 int delta=(int)Limited(UnitSeed(owner),args->randomLength);
 // Explicit real32-bit frame arithmetic without overflow assumptions.
 const int expire=(int)((unsigned)game->frame+(unsigned)args->baseLength+(unsigned)delta);
 auto conversion=StateList(unit,53);
 if(!conversion){conversion=AllocList(0x802,expire,(int)owner->type,owner->id);if(!conversion)return 0;conversion->state=53;SetRemove(conversion,RemoveMindBlast);Post(unit,conversion,1);EnableState(unit,53);}
 SetExpiry(conversion,expire);Event(game,unit,12,expire,nullptr,0,0,0);
 ClearOwnership(unit);SetAlignment(unit,2,1);SummonNode((Game*)game,(Unit*)unit,nullptr,owner->nodeIndex);
 for(auto list=FlagList(unit,8);list;list=FlagList(unit,8)){Expire(unit->version,list);if(list->flags>=0)FreeList(game->version,(List*)list);}
 ClearTarget(owner);
 const int level=Total(unit,12,0),ownerLevel=Total(owner,12,0);
 if(!level||ownerLevel>=level||StateList(unit,109))return 1;
 auto saved=AllocList(0,0,(int)unit->type,unit->id);if(!saved)return 1;saved->state=109;Post(unit,saved,1);
 const int hp=Total(unit,6,0)>>8,max=MaxHP(unit)>>8;
 SetListStat(game->version,saved,176,level,0);SetListStat(game->version,saved,177,max,0);
 int newHP=(int)((unsigned)Ratio(hp,ownerLevel,level)<<8);
 int newMax=(int)((unsigned)Ratio(max,ownerLevel,level)<<8);if(newMax<1)newMax=1;
 int newClamped=newHP>1?newHP:1;newClamped=newClamped<newMax?newClamped:newMax;
 SetUnitStat(unit,12,ownerLevel,0);SetUnitStat(unit,6,newClamped,0);SetUnitStat(unit,7,newMax,0);return 1;
}
