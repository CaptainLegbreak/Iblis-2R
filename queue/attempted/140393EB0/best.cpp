// Fullprimary SUnitDmg.cpp689 ApplyBurnDamage +complete398940 caller. Modern timestamp84/float expiry retained.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;char gap107[0x69];int frame;};
struct StatList{char gap[0x1C];int flags,state;float expiry;char gap28[0x40];StatList*next;char gap70[0x60];StatList*first,*second;char gapE0[0xA50];unsigned bits[1];};
struct D2UnitStrc{int type,classId,id,mode;char gap10[0x78];StatList*stats;char gap90[0x48];D2GameStrc*game;char gapE0[0x48];unsigned flagsEx;char gap12C[0x91];unsigned char version;};
struct Tables{char gap[0x2D0];int stateCount;};struct Slot{Tables*data;void*unused;};
extern Slot g_aDataTables[]; // 0x141E14C40
struct Record_1401B75D0{char gap[0x12];unsigned char flags;};struct Record_1400F94C0;struct StatRecord;
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
StatList*sub_0000000140253420(int,int,int,unsigned); // 0x140253420
void sub_0000000140253E30(D2UnitStrc*,StatList*,int); // 0x140253E30
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
using RemoveCallback=void(*)(unsigned char,D2UnitStrc*,int,StatList*); // independently supplied213000.cpp17 moderncallbackABI
void sub_0000000140255AD0(StatList*,RemoveCallback); // 0x140255AD0
void BurnRemoveCallback(unsigned char,D2UnitStrc*,int,StatList*); // 0x140393E10
// Address-only source-known burn-state remove hook, not an implementation/parity claim.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
struct Game;struct Unit;
void sub_0000000140336780(Game*,Unit*,int,unsigned,int,int,int); // 0x140336780
bool sub_00000001403367C0(Game*,Unit*,int,unsigned); // 0x1403367C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline StatList*GetStateList(D2UnitStrc*u,int state){D2_ASSERT(u);auto p=u->stats;if(p&&p->flags<0&&state){for(auto it=p->first;it;it=it->next)if(it->state==state)return it;for(auto it=p->second;it;it=it->next)if(it->state==state)return it;}return nullptr;}
inline D2GameStrc*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
__forceinline void EnableState(D2UnitStrc*u,int state){if(state<0)return;D2_ASSERT(u);if(state<GetTables(u->version)->stateCount){auto list=u->stats;if(list&&list->flags<0&&state<511){unsigned long long index=static_cast<unsigned long long>(state)>>5;unsigned mask=1u<<(unsigned(state)&31);unsigned old=list->bits[index];list->bits[index]=old|mask;if(!(old&mask)){auto version=u->version;unsigned long long offset=(GetTables(version)->stateCount+31)/32;list->bits[index+offset]|=mask;auto record=sub_00000001401B75D0(version,state);if(record&&(record->flags&2))u->flagsEx|=8;}}sub_00000001402AA2B0(u);}}

inline void Event(D2GameStrc*g,D2UnitStrc*u,int frame){sub_0000000140336780(reinterpret_cast<Game*>(g),reinterpret_cast<Unit*>(u),12,frame,0,0,0);}
inline void Expiry(StatList*p,int frame){if(frame>0)p->flags|=2;p->expiry=float(frame);}
inline int Base(unsigned char version,StatList*list,int stat){auto r=sub_00000001400F94C0(version,stat);if(!r)return 0;return sub_0000000140250EA0(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
// Non-original physical ignored-slot adaptation: complete verified3367C0 ignores its third int. Native entryR8=damage is untouched through inlined list/game getters before this call; all FOUR actualslots retained, no unknownpost-call carrier inferred.
// 0x140393EB0
void SUNITDMG_ApplyBurnDamage(D2UnitStrc*a,D2UnitStrc*d,int damage,int length){if(length<=0||damage<=0)return;auto list=GetStateList(d,115);auto g=GetGame(a);if(d&&d->type==1)sub_00000001403367C0(reinterpret_cast<Game*>(g),reinterpret_cast<Unit*>(d),damage,g->frame+1);int end=length+g->frame;
 if(!list){EnableState(d,115);auto fresh=sub_0000000140253420(2,end,a?a->type:6,a?unsigned(a->id):~0u);Event(g,d,end);sub_0000000140254220(g->version,fresh,74,-damage,0);if(fresh){sub_0000000140254220(g->version,fresh,84,g->frame,0);fresh->state=115;}sub_0000000140255AD0(fresh,BurnRemoveCallback);sub_0000000140253E30(d,fresh,1);
 }else if(-Base(g->version,list,74)<=damage){Expiry(list,end);sub_0000000140254220(g->version,list,84,g->frame,0);Event(g,d,end);sub_0000000140254220(g->version,list,74,-damage,0);}}
