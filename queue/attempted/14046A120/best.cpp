// Full SkillDruid.cpp1609 Event25 AbsorbElementalDamage; source-validated event table ordinal25.
#include "D2Assert.h"
struct Game {char prefix[0x106];unsigned char version;};
struct Unit;struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Record_1401B7560 {char prefix[0x74];short auraStat[6];char gap80[0x20];short auraState;};
// Partial real Damage slots; full Damage object remains caller-owned, never instantiated here.
struct DamageAbsorb {char prefix[0x20];int fire;char gap24[8];int lightning;char gap30[4];int cold;};
struct TablesAbsorb {char prefix[0x2D0];int states;char gap2D4[0x1298-0x2D4];int statCount;};
struct D2DataTablesSlotStrc {TablesAbsorb*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline TablesAbsorb*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x0000000140250EA0
struct Entry_140254A60;struct Unit_140254A60;
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014029D1C0(void*,int,int); // 0x000000014029D1C0
struct Unit140255130;
void sub_000000014029D440(Unit140255130*,int); // 0x000000014029D440
// Matched complete29D440 sets the gfx bit unconditionally: actual two-slot specialization of source flag1.
void sub_0000000140252850(unsigned char,void*); // 0x0000000140252850
// Source-known ordinary expiry/unlink API stays OPAQUE, as actual exact253270 caller already establishes. No downstream body work.
struct List;
void STATLIST_FreeStatList(unsigned char,List*); // 0x0000000140253270
inline int Value(unsigned char v,StatList*l,int id){if(!l)return 0;auto r=sub_00000001400F94C0(v,id);if(!r)return 0;return sub_0000000140250EA0(l,id<<16,reinterpret_cast<StatRecord*>(r));}
inline int Subtract(int*damage,int value){if(value<=*damage){*damage-=value;return 0;}value-=*damage;*damage=0;return value;}
static __forceinline int Ratio(int nValue,int nMultiplier,int nDivisor){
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
    return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier)) / nDivisor;
}
// 0x000000014046A120
int sub_000000014046A120(Game*g,int event,Unit*attacker,Unit*unit,DamageAbsorb*damage,int skill,int level){
 if(!attacker)return 0;if(!damage)return 0;
 auto record=sub_000000014006CD90(g->version,skill);
 if(!record||record->auraState<0||record->auraState>=GetTables(g->version)->states)return 0;
 auto list=reinterpret_cast<StatList*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(attacker),record->auraState));if(!list)return 0;
 int stat1=record->auraStat[1];if(stat1<0||stat1>=GetTables(g->version)->statCount)return 0;
 int value1=Value(g->version,list,stat1);if(value1<=0)return 0;
 int stat0=record->auraStat[0];if(stat0<0||stat0>=GetTables(g->version)->statCount)return 0;
 int value0=Value(g->version,list,stat0);
 // Equivalent value snapshots for each primary reduction; both results use the original pool and hit values.
 if(value0){if(damage->fire>0){int before=value0;int hit=damage->fire;damage->fire=before>hit?0:hit-before;value0=before>hit?before-hit:0;}if(damage->cold>0){int before=value0;int hit=damage->cold;damage->cold=before>hit?0:hit-before;value0=before>hit?before-hit:0;}if(damage->lightning>0){int before=value0;int hit=damage->lightning;damage->lightning=before>hit?0:hit-before;value0=before>hit?before-hit:0;}sub_0000000140254220(g->version,list,stat0,value0,0);}
 if(value0>0){int old=Value(g->version,list,84);int parameter=Ratio(100,value0,value1);
 // Literal primary abs(boolean comparison) is exactly this threshold, not abs of the numeric difference.
 if(parameter-old>=5){sub_000000014029D440(reinterpret_cast<Unit140255130*>(attacker),record->auraState);sub_0000000140254220(g->version,list,84,parameter,0);}
 }else{sub_000000014029D1C0(attacker,record->auraState,0);sub_0000000140252850(g->version,list);STATLIST_FreeStatList(g->version,reinterpret_cast<List*>(list));}
 return 1;
}
