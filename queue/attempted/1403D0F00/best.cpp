#include "D2Assert.h"
struct D2UnitStrc{int type,classId,id;unsigned mode;};struct Room;struct Quest;
struct Control{Quest*first;};
struct D2GameStrc{char pad[0x106];unsigned char version;char pad107[0x69];unsigned frame;char pad174[0x2064];Control*control;};
struct Op{D2GameStrc*game;D2UnitStrc*object;D2UnitStrc*player;char pad18[8];unsigned objectIndex;};
struct Quest{int id,pad4;D2GameStrc*game;unsigned char act,notIntro,active,last,state;char gap15[0x126];unsigned char activated;char gap13C[0x1d4];Quest*next;};
struct D2TxtRecord_0000000140254330{char pad[0x98];unsigned frames[8];char padB8[0xB0];};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs equivalent known ordinary unit prefix view, actual twoformals retained.
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs equivalent actual game/unit prefixes; canonical complete eight-slot event API retained.
void sub_0000000140320080(void*,D2UnitStrc*,D2UnitStrc*,unsigned short); // 0x0000000140320080
// iblis: differs equivalent ordinary D2UnitStrc prefix; actual canonicalfourformals inclunusedfirstslot retained. Opaque scroll helper, no transport body.
void QUESTS_StateDebug(Quest*,int); // 0x000000014031BB80
// iblis: differs equivalent actual quest prefix; unchanged opaque retail diagnostic.

inline unsigned Mode(D2UnitStrc*u){return u?u->mode:0;}
inline Quest* GetQuest(D2GameStrc*g,int id){if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
// Whole supported5DC570 +primarya1q5.cpp547; same modern quest lookup/return contract as verified object42.
// 0x00000001403D0F00
int OBJECTS_OperateFunction06_TowerTome(Op*op,int operate){if(Mode(op->object)>2)return 0;auto q=GetQuest(op->game,5);if(!q||!q->notIntro)return 0;if(Mode(op->object)==0){UNITS_ChangeAnimMode(op->object,1);auto row=sub_0000000140254330(op->game->version,op->objectIndex);Event(op->game,op->object,1,op->game->frame+(row->frames[1]>>8),nullptr,0,0,0);}sub_0000000140320080(op->game,op->player,op->object,127);if(q->state<=1){QUESTS_StateDebug(q,2);if(q->last<1)q->activated=1;}return 1;}

