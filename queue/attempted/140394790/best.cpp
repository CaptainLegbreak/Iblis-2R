#include "D2Assert.h"
extern "C" void*memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct Game;struct EventNode{unsigned char type;char a1[0x37];EventNode*next;};struct MonRecord{char a[0x8A];unsigned char aiDelay[3];};struct MonsterData{MonRecord*row;char a8[0x28];unsigned char flags;char a31[0x57];unsigned char config[16];};
struct Unit{int type,cls,id,mode;MonsterData*data;char a18[0xC0];Game*game;char aE0[0x44];unsigned flags,flagsEx;char a12C[0x1C];EventNode*events;};
struct Game{char a[0x101];unsigned char gameType;char a102[2];unsigned char difficulty,pad105,version,pad107;int rules;char a10C[0x64];int frame;};struct List;struct Game_140378920;struct Game_140335020;struct Unit_140335020;
void Toggle(void*,int,int); // 0x000000014029D1C0
int StayDeath(Unit*,int); // 0x000000014029D850
void sub_0000000140378920(Game_140378920*,Unit*,int); // 0x0000000140378920
void sub_0000000140335020(Game_140335020*,Unit_140335020*); // 0x0000000140335020
void Event(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
inline Game*GetGame(Unit*u){D2_ASSERT(u);return u->game;}
struct RulesValue{int mode;unsigned char difficulty,version,type,pad;};
inline RulesValue Rules(Game*g,MonsterData*d){RulesValue value={g->rules,g->difficulty,g->version,g->gameType,0};if(d->flags&4)memcpy(&value,d->config+4,8);return value;}
// Non-original defined aggregate value view of the known8B rules payload within observed16B override snapshot; no uninitialized padding read. Classic rules/type/difficulty roles retained.
// Full primary SUnitDmg845 RemoveFreeze, independently current3949C0 callback binding. Modern callback ABI explicitly supplied by ordinary213000.cpp17/31: dataset,Unit,state,List; all4retained.
// 0x0000000140394790
void RemoveFreeze(unsigned char version,Unit*u,int state,List*list){if(Dead(u)&&StayDeath(u,state))return;Toggle(u,state,0);sub_0000000140378920(reinterpret_cast<Game_140378920*>(GetGame(u)),u,1);if(!u||u->type!=1)return;auto g=GetGame(u);if(!g)return;if(u&&u->type==1&&u->data){auto row=u->data->row;if(row){auto rules=Rules(g,u->data);int delay;if(!rules.type&&!rules.mode)delay=row->aiDelay[0];else delay=row->aiDelay[rules.difficulty];if(delay<=0)delay=15;for(auto e=u->events;e;){auto next=e->next;if(e->type==2)sub_0000000140335020(reinterpret_cast<Game_140335020*>(g),reinterpret_cast<Unit_140335020*>(e));e=next;}Event(g,u,2,delay+g->frame,0,0,0);}}}
