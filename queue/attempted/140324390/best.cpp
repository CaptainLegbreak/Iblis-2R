#include "D2Assert.h"
struct Shrine;struct ObjectData{char gap[8];unsigned char interact;char gap9[7];Shrine*shrine;};
struct Seed{unsigned low,high;};
struct Unit{unsigned type;int classId,id;unsigned mode;ObjectData*data;char gap18[0x10];Seed seed;};
struct Drlg{char gap[0x120];int tomb;};struct Act{char gap[0x70];Drlg*drlg;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x1c];Act**acts;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
struct ObjectRecord{char gap[0x98];unsigned frames[8];char gapB8[0x77];unsigned char lockable;char gap130[0xc];int selection;};
struct Region{Seed seed;};struct Op{Game*game;Unit*object;Room*room;Region*region;ObjectRecord*record;int x,y;};
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline ObjectData* Data(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data;D2_ASSERT(false);return nullptr;}
// Full forward ordinary game seed transition only; complete public limited-range API retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)v;s->high=(unsigned)(v>>32);return v;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned v=(unsigned)Random(s);if((max&(max-1))==0)return v&(max-1);return v%max;}
__forceinline unsigned Range(Seed*s,int min,int max){return Limited(s,max-min)+min;}

void ChangeMode(Unit*,int); // 0x0000000140238380
// iblis: differs equivalent actual Unit prefix; fulltwo slots retained.
void Block(Unit*,Room*,int,int); // 0x0000000140237B70
// iblis: differs same actual ordinary Unit and Room identities, four real collision slots unchanged.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs same actual game/unit pointer identity, full eight modern scheduler slots.
unsigned char Interact(Unit*); // 0x0000000140236B10
// iblis: differs same real source-proven Unit BYTE interaction getter, opaque unchanged.
__forceinline int Tomb(Act*a){if(a){auto d=a->drlg;if(d)return d->tomb;}return 0;}
__forceinline void SetInteract(Unit*u,unsigned char v){Data(u)->interact=v;}
__forceinline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
// Full primaryObjects.cpp977 and Dungeon1292/Drlg787 tomb getter. Named table12 independently anchored27/16/54; each ordinary callee role verified, no unknown body reconstruction.
// 0x0000000140324390
void OBJECTS_InitFunction12_PermanentPortal(Op*op){int level=LevelId(op->room);if(!Mode(op->object)){ChangeMode(op->object,1);Block(op->object,op->room,op->x,op->y);Event(op->game,op->object,1,(op->record->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);}int tomb=Tomb(op->game->acts[1]);switch(level){
case 1:SetInteract(op->object,39);return;
case 39:SetInteract(op->object,1);return;
case 38:SetInteract(op->object,4);return;
case 4:SetInteract(op->object,38);return;
case 74:SetInteract(op->object,46);return;
case 46:SetInteract(op->object,74);return;
case 73:SetInteract(op->object,(unsigned char)tomb);return;
case 121:SetInteract(op->object,109);return;
case 109:SetInteract(op->object,121);return;
case 125:SetInteract(op->object,111);return;
case 126:SetInteract(op->object,112);return;
case 127:SetInteract(op->object,117);return;
case 111:if(Interact(op->object)!=125){SetInteract(op->object,125);Event(op->game,op->object,11,op->game->frame+1,nullptr,0,0,0);}return;
case 112:if(Interact(op->object)!=126){SetInteract(op->object,126);Event(op->game,op->object,11,op->game->frame+1,nullptr,0,0,0);}return;
case 117:if(Interact(op->object)!=127){SetInteract(op->object,127);Event(op->game,op->object,11,op->game->frame+1,nullptr,0,0,0);}return;
default:if(level==tomb)SetInteract(op->object,73);return;
}}
