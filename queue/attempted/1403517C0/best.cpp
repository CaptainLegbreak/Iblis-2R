#include "D2Assert.h"
// Full SUNITDMG_ComputeExperienceGain, supplied SUnitDmg3457 with helpers3395/3420.
// Independent exact DistributeExperience39D870 caller establishes all five inputs.
struct StatList;struct StatRecord;struct D2GameStrc{char gap[0x106];unsigned char version;};
struct Ai{char gap[0x60];D2GameStrc*game;int ownerId,ownerType;};
struct MonsterData{char gap[0x38];Ai*ai;};
struct D2UnitStrc{int type,cls,id,mode;MonsterData*monster;char gap18[0x70];StatList*stats;char gap90[0x12D];unsigned char version;};
struct ExperienceRow{int levels[8];int ratio;};
struct D2DataTablesStrc{char gap[0x1500];ExperienceRow*experience;unsigned long long count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct D2PetInfo_363FA0{char gap[8];int hireling;};struct Unit_363FA0;
struct Record_14026DD20{char gap[0x20];int expPerLevel;};
StatRecord* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
Record_14026DD20* sub_000000014026DD20(unsigned char,int,int,int); // 0x000000014026DD20
D2PetInfo_363FA0* sub_0000000140318C20(Unit_363FA0*,int); // 0x0000000140318C20
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
int SUNITDMG_ApplyLevelDifferenceFactor_CurrentOrder(int,int,int); // 0x0000000140351640
// Modern argument order is attacker level, defender level, experience; all three retained.
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,int){if(!u)return 0;auto stats=u->stats;if(!stats)return 0;auto r=sub_00000001400DD5D0(u->version,stat);if(!r)return 0;return GetTotal(stats,stat<<16,r);}
__forceinline int GetExpRatio(ExperienceRow*rows,int level){if(level<=0)return rows->ratio;if(level>rows->levels[0])return 0;return rows[level+1].ratio;}
__forceinline int ApplyRatioShift(int value,int ratio,int shift){if(shift>0&&shift<32){
 // non-original: defined view of the observed 32-bit CL shift count and low32 multiplication.
 // Hardware masks this count; no bound on data-supplied ratio is assumed.
 unsigned count=static_cast<unsigned>(shift+(ratio>>shift))&31u;
 if(value>(0x7FFFFFFF>>count))return static_cast<int>(static_cast<unsigned>(value>>shift)*static_cast<unsigned>(ratio));
 return static_cast<int>(static_cast<unsigned>(value)*static_cast<unsigned>(ratio))>>shift;
 }return value;}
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

__forceinline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc*u){if(!u||u->type!=1||!u->monster||!u->monster->ai||!u->monster->ai->game)return nullptr;auto ai=u->monster->ai;return sub_000000014032BC80(ai->game,ai->ownerType,ai->ownerId);}
__forceinline unsigned HirelingExp(int level,int coefficient){unsigned n=static_cast<unsigned>(level);return static_cast<unsigned>(coefficient)*(n+1)*n*n;}
__forceinline unsigned CapHireling(D2GameStrc*g,D2UnitStrc*u,int level,unsigned value){if(u&&u->type==0)return value;auto owner=AIGENERAL_GetMinionOwner(u);if(!owner||owner->type!=0)return 0;auto info=sub_0000000140318C20(reinterpret_cast<Unit_363FA0*>(owner),u?u->id:-1);if(!info)return 0;auto r=sub_000000014026DD20(g->version,g->version!=1,info->hireling,level);if(!r)return 0;unsigned maximum=(HirelingExp(static_cast<int>(static_cast<unsigned>(level)+1),r->expPerLevel)-HirelingExp(level,r->expPerLevel))>>6;return value>maximum?maximum:value;}
// 0x00000001403517C0
int SUNITDMG_ComputeExperienceGain(D2GameStrc*g,D2UnitStrc*u,int level,int defenderLevel,int experience){
 if(experience>0x7FFFFF)experience=0x7FFFFF;
 if(experience<=0)return 1;
 int cls=(u&&u->type==0)?u->cls:0;if(cls<0||cls>=8)cls=0;
 auto tables=DATATBLS_GetDataTables(g->version);
 // Actual current cached table and row pointers are captured before the opaque factor call.
 auto rows=tables->experience;
 if(level>=rows->levels[cls])return 0;
 int result=SUNITDMG_ApplyLevelDifferenceFactor_CurrentOrder(level,defenderLevel,experience);
 if(result>0&&tables->count){int ratio=GetExpRatio(rows,level);int shift=GetExpRatio(rows,0);result=ApplyRatioShift(result,ratio,shift);}
 int pct=STATLIST_UnitGetStatValue(u,85,0);
 if(pct)result+=DATATBLS_ApplyRatio(result,pct,100);
 return CapHireling(g,u,level,result);
}
