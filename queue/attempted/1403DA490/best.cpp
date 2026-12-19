#include "D2Assert.h"
struct Event{unsigned char type;char gap[0x37];Event*next;};struct AI{char gap[0x44];int counter;};struct Monster{char gap[0x1A];unsigned short flags;char gap1C[0x1C];AI*ai;};struct Stats;struct Path{unsigned short p0,x,p4,y;char p8[8];int sx,sy;};struct Unit{int type,cls,id,mode;Monster*monster;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags,flagsEx;char gap12C[0x1C];Event*events;char gap150[0x6D];unsigned char version;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};struct MonRecord{char gap[0x68];short hasSkill;char gap6A[0x26];short params[8][3];};struct Style{int value;unsigned char first,second,third;};struct Tables{char gap[0x410];unsigned*undead;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B table slots, proved undead-mask pointer410.
MonRecord*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs actual MonStats record, consumed68/params90 fields.
int sub_0000000140255080(Unit*); // 0x140255080
void sub_0000000140335020(Game*,Event*); // 0x140335020
// iblis: differs equivalent actual Game/Event prefix.
int sub_000000014029D720(Unit*,unsigned*); // 0x14029D720
// iblis: differs complete primary state-mask predicate int return, observed TEST EAX; existing pointer declaration weak.
// Source-known CheckStateMask API, all actual formals, no bodyclaim.
int sub_0000000140294290(Unit*,int); // 0x140294290
// iblis: differs equivalent actual Unit identity, consumed prefix.
// Source-known IsConsumeable API, actual secondzero retained.
struct Room;Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs equivalent actual Room/Unit identity.
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(Room*,int,int,int); // 0x1402AB7E0
Style sub_0000000140377340(Game*,Unit*); // 0x140377340
// iblis: differs actual8B context and equivalent partial Game/Unit.
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x140336780
// iblis: differs equivalent actual Game/Unit and full seven slots.
void sub_000000014042C430(Game*,Unit*,unsigned char,int,Unit*,int,int,unsigned char); // 0x14042C430
// Source-known UseSkill actual eight slots, including modern finalbyte0, preserved.
inline unsigned char Version(Unit*u){D2_ASSERT(u);if(u)return u->version;return 0;}
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline void Delete(Game*g,Unit*u){if(u)for(Event*e=u->events;e;){Event*n=e->next;if(e->type==2)sub_0000000140335020(g,e);e=n;}}
inline int Dead(Unit*u){if(!u)return 1;int flag=0;if(u)flag=(u->flags>>16)&1;if(flag)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}return(u->flagsEx&0x4000000)!=0;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;}if(u->path)return u->path->x;return 0;}inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;}if(u->path)return u->path->y;return 0;}
inline int Counter(Unit*u){if(u&&u->type==1&&u->monster&&u->monster->ai)return u->monster->ai->counter;return 0;}inline void Counter(Unit*u,int n){if(u&&u->type==1&&u->monster&&u->monster->ai)u->monster->ai->counter=n;}
// Full primary MonsterUnique1748 with actual modern context/eventId/record68 eligibility retained.
// 0x1403DA490
void sub_00000001403DA490(Game*g,Unit*u,unsigned char mod,int unique){auto row=sub_000000014006CAE0(g->version,u?u->cls:-1);D2_ASSERT(u);Delete(g,u);if(!Dead(u)||sub_000000014029D720(u,GetTables(Version(u))->undead))return;if(u->type==1&&u->monster&&(u->monster->flags&8))return;if(sub_0000000140255080(u)==2)return;if(COLLISION_CheckCollisionMaskWithAdjacentCells(UNITS_GetRoom(u),X(u),Y(u),0x3C01)){auto c=sub_0000000140377340(g,u);EVENT_SetEvent(g,u,7,g->frame+10*row->params[0][c.first]+1,mod,0,0);}else if(Counter(u)<2&&sub_0000000140294290(u,0)){auto r=sub_000000014006CAE0(u->version,(short)u->cls);if(r->hasSkill&&sub_0000000140255080(u)==0){sub_000000014042C430(g,u,8,293,nullptr,0,0,0);u->flags&=0xFBFDFFFFu;Counter(u,Counter(u)+1);Delete(g,u);EVENT_SetEvent(g,u,2,g->frame+51,0,0,0);}}}
