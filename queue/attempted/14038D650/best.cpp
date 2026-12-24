#include "D2Assert.h"
struct Room;struct Coord{int x,y;};struct Path{unsigned short fX,x,fY,y;char u8[8];Coord pos;};struct ObjectData{char u0[8];unsigned char interact;};struct Unit{int type;unsigned classId;int id,mode;ObjectData*object;char u18[0x20];Path*path;char u40[0x72];unsigned short sound;char uB4[4];void*soundTarget;char uC0[0x64];unsigned flags;char u128[0x38];Unit*next;};struct Room{char u0[0xa8];Unit*first;};struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};struct ObjectRecord{char u0[0x9c];unsigned frames1;char tail[0xc8];};
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same real Unit/Room pointer prefixes as canonical source.
unsigned char Interact(Unit*); // 0x0000000140236B10
// iblis: differs same physical ordinary unit pointer accessor view.
void ChangeMode(Unit*,int); // 0x0000000140238380
ObjectRecord* GetObject(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs actual168B record with framecount9C, same canonical pointerresult.
void SetEvent(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs complete known ordinary8formal event ABI; source typed game/unit pointer aliases.
int Edge(Unit*,Unit*); // 0x00000001402818C0
// iblis: differs fullprimaryDRLG UnitEdgeDistance two realunit arguments; canonical oldUnit*/void*weakview.
void Damage(Game*,Unit*,Unit*,int); // 0x00000001404486B0
void Refresh(Unit*); // 0x0000000140262540
// iblis: differs actual ordinary Unitpointer prefix.
inline int Mode(Unit*u){return u?u->mode:0;}
inline void SetInteract(Unit*u,unsigned char v){D2_ASSERT(u);D2_ASSERT(u->type==2);u->object->interact=v;}
inline Unit* First(Room*r){D2_ASSERT(r);return r->first;}
inline void Coords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:*c=u->path->pos;break;default:if(auto p=u->path){c->x=p->x;c->y=p->y;}else{c->x=0;c->y=0;}}}
// Actual SUnit.cpp607 AttachSound body, independent exactSummitDoor source.
inline void Sound(Unit*u){D2_ASSERT(u);u->sound=13;u->soundTarget=nullptr;Refresh(u);u->flags|=0x400;}
// Complete actualprimaryObjMode787 source +anchoredObjectEvent3. Dead coordinate stores naturally eliminated; real Unit assertion retained.
// 0x14038D650
void D2GAME_SpikeTraps(Game*g,Unit*object){int mode=0;if(object)mode=object->mode;Room*room=UNITS_GetRoom(object);int armed=0;switch(Interact(object)){case 1:armed=1;case 0:{Coord c;Coords(object,&c);int warning=0,damage=0;Unit*u=First(room);if(u){do{int type=u?u->type:-1;int state=Mode(u);if(type==0&&state!=17&&Edge(object,u)<=0){if(armed){Damage(g,object,u,0);damage=1;}else{Sound(object);warning=1;}}u=u->next;}while(u);if(warning){SetInteract(object,1);SetEvent(g,object,3,g->frame+25,nullptr,0,0,0);return;}}if(armed){if(damage==1){SetInteract(object,2);ChangeMode(object,1);}else SetInteract(object,0);SetEvent(g,object,3,(GetObject(g->version,object?object->classId:~0u)->frames1>>8)+g->frame+1,nullptr,0,0,0);return;}break;}case 2:if(mode){ChangeMode(object,0);SetInteract(object,0);}SetEvent(g,object,3,g->frame+15,nullptr,0,0,0);return;}SetEvent(g,object,3,g->frame+15,nullptr,0,0,0);}
