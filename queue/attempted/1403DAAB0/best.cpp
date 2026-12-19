#include "D2Assert.h"
struct StatList{char gap[0x1C];int flags;char gap20[0x48];StatList*next;char gap70[0x60];StatList*last;};
struct Unit{int type,classId;char gap8[0x80];StatList*stats;};struct Game{char gap[0x106];unsigned char version;};struct RoomEx;struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};struct Style{int value;unsigned char first,second,third;};
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs equivalent actual Room/Unit identities, partial consumed layouts.
Style sub_0000000140377340(Game*,Unit*); // 0x140377340
// iblis: differs equivalent actual8B context and partial Game/Unit pointer views.
int sub_0000000140334B10(Game*,int,int,int); // 0x140334B10
// Source-known MonsterLevelInArea API, modern leading dataset-context Game pointer retained; no helperbody claim.
void SetStat(Unit*,int,int,unsigned short); // 0x140254410
// iblis: differs actual primary layer unsigned short, canonical majority int weak; physical zero16 preserved.
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
inline StatList*GetList(Unit*u){if(!u||!u->stats||u->stats->flags>=0)return nullptr;auto s=u->stats->last;while(s){if(s->flags&1)return s;s=s->next;}return nullptr;}
inline const int&Max(const int&a,const int&b){return a<=b?b:a;}inline const int&Min(const int&a,const int&b){return a<b?a:b;}
inline void Write(Game*g,StatList*s,int stat,int value){if(s)STATLIST_SetStatValue(g->version,s,stat,value,0);}
// Full primary MonsterUnique.cpp1832, current context-based area-level lookup and dataset-aware stat setter retained.
// 0x1403DAAB0
void sub_00000001403DAAB0(Game*g,Unit*u,int mod,int unique){int level=2;auto room=UNITS_GetRoom(u);int id=room?room->ex->level->id:0;if(id){Style c=sub_0000000140377340(g,u);level=Max(1,sub_0000000140334B10(g,id,c.first,c.second!=1));}int toHit=Min(level+50,90);SetStat(u,12,level,0);SetStat(u,19,toHit,0);D2_ASSERT(u&&u->type==1);auto list=GetList(u);switch(u->classId){case 326:Write(g,list,21,0);Write(g,list,22,0);Write(g,list,48,level>>1);Write(g,list,49,(3*level)>>1);break;case 327:case 328:Write(g,list,21,Min((level>>1)+1,level));Write(g,list,22,level);break;case 329:Write(g,list,21,0);Write(g,list,22,0);Write(g,list,57,level);Write(g,list,58,2*level);Write(g,list,59,2*level);break;case 330:case 369:Write(g,list,21,0);Write(g,list,22,0);Write(g,list,50,level>>1);Write(g,list,51,(3*level)>>1);break;}}


