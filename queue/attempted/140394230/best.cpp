// Fullprimary SUnitDmg.cpp753 ApplyColdState +complete398940 caller proves modern3slots(attacker,defender,length).
// Current float expiry and modern dataset layouts are labelled local adaptations. Ordinary external APIs opaque.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x104];unsigned char difficulty,gap105,version;char gap107[0x69];int frame;};
struct StatList{char gap[0x1C];int flags,state;float expiry;char gap28[0x40];StatList*next;char gap70[0x60];StatList*first,*second;char gapE0[0xA50];unsigned bits[1];};
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type,classId,id,mode;char gap10[0x18];Seed seed;char gap30[0x58];StatList*stats;char gap90[0x48];D2GameStrc*game;char gapE0[0x48];unsigned flagsEx;char gap12C[0x91];unsigned char version;};
struct Record_14006CAE0{char gap[0x1BA];signed char cold[3];};
struct Record_14006CB50{char gap[6];unsigned char flags;};
struct Record_1401B75D0{char gap[0x12];unsigned char flags;};
struct Difficulty{char gap[0x14];int coldDiv;char gap18[0x6C];};
struct Tables{char gap[0x2D0];int stateCount;char gap2D4[0x1244];Difficulty*difficulties;int difficultyCount;};
struct Slot{Tables*data;void*unused;};extern Slot g_aDataTables[]; // 0x141E14C40
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
Record_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x14006CB50
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
StatList*sub_0000000140253420(int,int,int,unsigned); // 0x140253420
void sub_0000000140253E30(D2UnitStrc*,StatList*,int); // 0x140253E30
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
void sub_0000000140255AD0(StatList*,void(*)(D2UnitStrc*,int,StatList*)); // 0x140255AD0
void sub_000000014027FE50(D2UnitStrc*,const char*,int); // 0x14027FE50
void sub_000000014029D1C0(D2UnitStrc*,int,int); // 0x14029D1C0
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
struct Game;struct Unit;
void sub_0000000140336780(Game*,Unit*,int,unsigned,int,int,int); // 0x140336780
void SUNITDMG_RemoveShatterState(D2UnitStrc*,int,StatList*); // 0x140393D10
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline StatList*GetStateList(D2UnitStrc*u,int state){D2_ASSERT(u);auto p=u->stats;if(p&&p->flags<0&&state){for(auto it=p->first;it;it=it->next)if(it->state==state)return it;for(auto it=p->second;it;it=it->next)if(it->state==state)return it;}return nullptr;}
inline D2GameStrc*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
inline Difficulty*GetDifficulty(unsigned char version,int difficulty){auto t=GetTables(version);int value=difficulty>0?difficulty:0;int last=t->difficultyCount-1;value=value<last?value:last;return t->difficulties+value;}
// Full real States/StatsEx set-bit path, constant state lets source mask shift fold; no altered reads/extra guards.
__forceinline void EnableState(D2UnitStrc*u,int state){if(state<0)return;D2_ASSERT(u);if(state<GetTables(u->version)->stateCount){auto list=u->stats;if(list&&list->flags<0&&state<511){unsigned index=unsigned(state)>>5;unsigned mask=1u<<(unsigned(state)&31);unsigned old=list->bits[index];list->bits[index]=old|mask;if(!(old&mask)){auto version=u->version;auto offset=(GetTables(version)->stateCount+31)/32;list->bits[index+offset]|=mask;auto record=sub_00000001401B75D0(version,state);if(record&&(record->flags&2))u->flagsEx|=8;}}sub_00000001402AA2B0(u);}}
inline void Event(D2GameStrc*g,D2UnitStrc*u,int frame){sub_0000000140336780(reinterpret_cast<Game*>(g),reinterpret_cast<Unit*>(u),12,frame,0,0,0);}
inline void Expiry(StatList*p,int frame){if(frame>0)p->flags|=2;p->expiry=float(frame);}
inline unsigned Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=unsigned(n);s->high=unsigned(n>>32);return unsigned(n);}
// 0x140394230
void SUNITDMG_ApplyColdState(D2UnitStrc*a,D2UnitStrc*d,int length){if(length<=0)return;auto list=GetStateList(d,11);auto g=GetGame(a);int effect;
 if(!d||d->type!=1)effect=-50;else{auto row=sub_000000014006CAE0(g->version,d->classId);if(!row)effect=-50;else effect=row->cold[g->difficulty];}if(!effect)return;
 if(d&&d->type==1&&effect<0){int divisor=GetDifficulty(g->version,g->difficulty)->coldDiv;if(divisor)length/=divisor;}length=length>1?length:1;int end=g->frame+length;
 if(!list){EnableState(d,11);auto fresh=sub_0000000140253420(2,end,a?a->type:6,a?unsigned(a->id):~0u);Event(g,d,end);if(fresh)fresh->state=11;sub_0000000140255AD0(fresh,SUNITDMG_RemoveShatterState);sub_0000000140253E30(d,fresh,1);sub_0000000140254220(g->version,fresh,67,effect,0);sub_0000000140254220(g->version,fresh,68,effect,0);sub_0000000140254220(g->version,fresh,69,effect,0);sub_000000014027FE50(d,".\\UNIT\\SUnitDmg.cpp",0);
 }else if(int(list->expiry)<end){Expiry(list,end);Event(g,d,end);}
 if(int(Roll(&d->seed)%100)<20&&d&&d->type==1){auto row=sub_000000014006CB50(d->version,d->classId);if(!row||!(row->flags&8)){EnableState(d,107);return;}}sub_000000014029D1C0(d,107,0);
}
