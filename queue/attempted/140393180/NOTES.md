
## 2r-lanes0406-esk (esk), 2026-12-19 20:56:42

Full positive source identitySUnitDmg579 +complete parent398940 currentthreeinputs attacker,defender,length. Direct APIs ordinary existing records/stats/event/callback registration, no protected body read. Callback3AEE60 keptaddress-only. Current local modern difficulty stun clamp faithfully added to classic13 limit; full actual StatesToggle/GetStatList loops and all six retail assertions retained.

Three fullbody probes: first1014normalized (1049raw) had an emitted LOCAL Data helper hiding one retail assert outside main; NOT viable native-main fidelity baseline. Forceinline actual existing Data helper, full Min(Max(difficulty,0),count-1) difficulty getter and actual int Boss flag return restores allSIX assertion sites,1060norm/native1036 (1102raw). Actual cap snapshot/inverted Min operand plus null-first Version gave1062, inert/worse; restored full1060source.

Remaining broad parent CFG: compiler puts Hireling/difficulty branch after existing-state search vs native inline; length/attacker RSI/RDI swapped, state-toggle volatile-register allocation and bit-bank addressing phase. No fake padding/qualifiers/uses, assertion/checker changes, omitted source inputs or clobber assumptions. Sourcebelow is complete faithful1060 baseline even if queue metric keeps earlier1014 with LOCALCALL; do not borrow helper clobbers/parity from any probe.
#include "D2Assert.h"
struct Game{char gap[0x104];unsigned char difficulty;char gap105;unsigned char version;char gap107[0x69];int frame;};
struct StatList{char gap0[0x1C];unsigned flags;int state;float expire;char gap28[0x40];StatList*next;};
struct Stats{char gap0[0x1C];int flags;char gap20[0xB0];StatList*first,*second;char gapE0[0xA50];unsigned bits[1];};
struct MonsterData{char gap[0x1A];unsigned char flags;};struct Seed{unsigned low,high;};
struct D2UnitStrc{int type,classId,id;char gapC[4];MonsterData*monster;char gap18[0x10];Seed seed;char gap30[0x58];Stats*stats;char gap90[0x48];Game*game;char gapE0[0x48];unsigned flagsEx;char gap12C[0x91];unsigned char version;};
struct Difficulty{char gap0[0x4C];int stun;char gap50[0x34];};
struct Tables{char gap0[0x2D0];int states;char gap2D4[0x1244];Difficulty*difficulties;int count;};struct Slot{Tables*table;void*unused;};
extern Slot g_aDataTables[4]; // 0x141E14C40
struct Record_14006CAE0{char gap0[0x3C];unsigned char flags;char gap3D[0x2B];short velocity;};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
struct MonsterInfo{char gap[0xC];int enabled;};MonsterInfo*sub_00000001402B5C00(unsigned char,int,int); // 0x1402B5C00
StatList*sub_0000000140253420(int,int,int,int); // 0x140253420
void sub_0000000140255AD0(StatList*,void(*)()); // 0x140255AD0
void sub_00000001403AEE60(); // 0x1403AEE60
void sub_0000000140253E30(D2UnitStrc*,StatList*,int); // 0x140253E30
struct Record_1401B75D0{char gap[0x12];unsigned char flags;};Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
void sub_0000000140336780(Game*,D2UnitStrc*,int,unsigned,int,int,int); // 0x140336780
__forceinline Tables*Data(unsigned char version){D2_ASSERT((unsigned char)(version-1)<=2);return g_aDataTables[version].table;}
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline unsigned Roll(D2UnitStrc*u){D2_ASSERT(u);unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.low=(unsigned)n;u->seed.high=(unsigned)(n>>32);return(unsigned)n;}
inline int Boss(D2UnitStrc*u){if(u->type==1){auto row=sub_000000014006CAE0(u->version,u->classId);if(row)return row->flags&0x40;}return false;}
inline bool Hireling(D2UnitStrc*u){if(u->type!=1)return false;auto row=sub_00000001402B5C00(u->version,u->version!=1,u->classId);return row&&row->enabled;}
inline const int&Min(const int&a,const int&b){return a>b?b:a;}
inline const int&Max(const int&a,const int&b){return a<b?b:a;}
inline Difficulty*DifficultyRecord(unsigned char version,int difficulty){auto table=Data(version);int index=Min(Max(difficulty,0),table->count-1);return table->difficulties+index;}
inline int StunLimit(Game*g){return DifficultyRecord(g->version,g->difficulty)->stun;}
inline StatList*State(D2UnitStrc*u){D2_ASSERT(u);auto stats=u->stats;if(stats&&stats->flags<0){for(auto p=stats->first;p;p=p->next)if(p->state==21)return p;for(auto p=stats->second;p;p=p->next)if(p->state==21)return p;}return nullptr;}
inline Game*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
inline void Toggle(D2UnitStrc*u){if(Data(u->version)->states<=21)return;auto stats=u->stats;if(stats&&stats->flags<0){unsigned old=stats->bits[0];stats->bits[0]=old|0x200000;if(!(old&0x200000)){int words=(Data(u->version)->states+31)/32;stats->bits[words]|=0x200000;auto record=sub_00000001401B75D0(u->version,21);if(record&&(record->flags&2))u->flagsEx|=8;}}sub_00000001402AA2B0(u);}
// FullprimarySUnitDmg579 ApplyStun; complete source-identified ExecuteEvents parent398940 establishes current(attacker,defender,length) physicalorder. Modern hireling difficulty-table stun cap is local source-preserving adaptation of the former13 limit, retaining all actual retail checks and ordinary opaque APIs. Callback address-only, no callback/dependency implementation.
// 0x140393180
void sub_0000000140393180(D2UnitStrc*attacker,D2UnitStrc*defender,int length){if(length<=0)return;if(defender&&defender->type==1){if(defender->monster&&(defender->monster->flags&8)&&(int)(Roll(attacker)%100)<90)return;if(Boss(defender))return;if(!sub_000000014006CAE0(Version(attacker),(short)defender->classId)->velocity)return;if(Hireling(defender)){length=Min(length,StunLimit(defender->game));if(length<=0)return;}}length=Min(length,250);auto state=State(defender);auto game=GetGame(attacker);int end=(int)((unsigned)game->frame+(unsigned)length);if(!state){auto next=sub_0000000140253420(2,end,attacker?attacker->type:6,attacker?attacker->id:-1);sub_0000000140336780(game,defender,12,end,0,0,0);if(next)next->state=21;sub_0000000140255AD0(next,sub_00000001403AEE60);sub_0000000140253E30(defender,next,1);Toggle(defender);}else{if(end>0)state->flags|=2;state->expire=(float)end;sub_0000000140336780(game,defender,12,end,0,0,0);}}
