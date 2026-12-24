#include "D2Assert.h"
struct Path;struct Stats{char u0[0x1c];int flags;};struct Unit{int type,classId,id,mode;char u10[0x28];Path*path;char u40[0x48];Stats*stats;char u90[0x80];int hitClass;char u114[0xa9];unsigned char version;};struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};struct MonStats{char u0[0x32];short baseId;};struct MonStats2{char u0[0xf0];unsigned char modeFlags;};struct Tables{char u0[0x2d0];int states;char u2d4[0xcc4];int monsters;};struct Slot{Tables*t;void*unused;};extern Slot data[]; // 0x0000000141D259C0
void ResetPath(Path*); // 0x0000000140225F60
// iblis: differs source-proven actual Pathpointer vs namedcanonical partialpath prefix.
MonStats2* GetMon2(unsigned char,int); // 0x0000000140067150
// iblis: differs complete ordinary recordprefix exposes nModeFlagsF0; canonicalrecordsamepointer.
MonStats* GetMon(unsigned char,int); // 0x00000001400670E0
// iblis: differs actual ordinaryrecord baseId32; canonicalsamepointer.
void SetEvent(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs full8gameplay event formals/canonicalpointeraliases.
struct ModeChange{int mode,value;Unit*unit;char tail[0x20];};
void InitMode(Unit*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs same actual48B mode-change record established by submitteddefinition, opaque fullinitializer.
int ChangeMode(Game*,ModeChange*,int); // 0x000000014038C4A0
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return data[v].t->states;}
inline int MonCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return data[v].t->monsters;}
inline int BaseId(Unit*u,int id){auto r=GetMon(u->version,id);if(r)return r->baseId;return id;}
inline bool HasMode(unsigned char v,int id){auto r=GetMon2(v,id);return r&&(r->modeFlags&8);}
inline int State(Unit*u,int state){if(u)switch(u->type){case 0:case 1:case 3:if(state>=0&&state<Count(u->version)){auto s=u->stats;if(s&&s->flags<0)return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(s)+0xb30)[state>>5]&(1u<<(state&31));}}return 0;}
// FullprimaryMonsterMode2130, actualD2RInitMode helper replaces oldflat mode/skillclear initialization using submitted48B ABI.
// 0x14038BC40
void MONSTERMODE_EndKnockback(Game*g,Unit*u){ResetPath(DynamicPath(u));int id=u->classId;if(!HasMode(g->version,id)){SetEvent(g,u,2,g->frame+1,nullptr,0,0,0);return;}bool leaper=false;if(u->type==1){int base=BaseId(u,id);if(base>=0&&base<MonCount(g->version)&&base==78)leaper=true;}if(!leaper){ModeChange m;InitMode(u,3,&m);u->hitClass=160;ChangeMode(g,&m,1);return;}unsigned frame;if(State(u,21))frame=g->frame+45;else frame=g->frame+15;SetEvent(g,u,2,frame,nullptr,0,0,0);}
