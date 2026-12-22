#include "D2Assert.h"
struct Quest;struct Control{Quest*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};struct Unit{int type,index,id;unsigned mode;char gap10[0xa2];unsigned short sound;char gapB4[4];Unit*soundTarget;char gapC0[0x64];unsigned flags;};struct Op{Game*game;Unit*object;Unit*player;void*unused;int index;};struct Record{char gap[0x9c];unsigned frames;char tail[0xc8];};
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
Record* GetObject(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs actual168-byte object-record framecount9C view.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs sameordinarygame/unitpointer prefixes and full8inputs; unsignedframe.
int Mode(Unit*u){return u?u->mode:0;}
struct Ex{unsigned char talked,timer,need,active;char gap4[8];unsigned char seals[5];char gap11[7];unsigned long long tick;char gap20[0x38];int bosses;char tail[4];};struct Quest{int id;char gap4[0x1c];Ex ex;char gap80[0x290];Quest*next;};
void KillMonsters(Game*,Ex*); // 0x0000000140433E40
bool SpawnDiablo(Game*, Quest*); // 0x0000000140433400
struct D2GameStrc;struct D2QuestDataStrc;
typedef bool(*QUESTUPDATE)(D2GameStrc*,D2QuestDataStrc*);
void QUESTS_CreateTimer(D2QuestDataStrc*,QUESTUPDATE,int); // 0x00000001403669E0
inline Quest* GetQuest(Game*g){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==23)return q;return nullptr;}
inline int Class(Unit*u){if(!u)return -1;return u->index;}
// Full primarya4q2.cpp1027+modern5E4A40, actual pointerrange seal test and all existing modeassert/failure behavior.
// 0x0000000140434620
int OBJECTS_OperateFunction52_DiabloSeal(Op*o,int operate){if(Mode(o->object))return 0;UNITS_ChangeAnimMode(o->object,1);auto r=GetObject(o->game->version,o->index);Event(o->game,o->object,1,(r->frames>>7)+o->game->frame,nullptr,0,0,0);auto q=GetQuest(o->game);auto ex=&q->ex;const unsigned id=Class(o->object);if(id<392)return 1;if(id>396)return 1;ex->seals[id-392]=1;for(const unsigned char&seal:ex->seals)if(!seal)return 1;if(ex->bosses!=3)return 1;KillMonsters(o->game,ex);if(!ex->timer){ex->tick=0;ex->need=1;ex->active=0;ex->timer=1;QUESTS_CreateTimer(reinterpret_cast<D2QuestDataStrc*>(q),reinterpret_cast<QUESTUPDATE>(SpawnDiablo),1);}D2_ASSERT(Mode(o->object)!=0);return 1;}

// Primary nullable class getter returnsint; the supported caller then captures its identical32bits in unsigned nClassId.
