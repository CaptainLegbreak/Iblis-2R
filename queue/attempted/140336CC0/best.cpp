#include "D2Assert.h"
// Complete Codex OBJECTS/objrgn.cpp807, source-anchored object init17. Ordinary waypoint activation/storage cleanup.
struct RoomEx{char gap[0x90];struct Level*level;};struct Level{char gap[0x1f8];int id;};struct Room{char gap[0x18];RoomEx*ext;char gap20[0x60];int x,y,w,h;};
struct Node{Room*room;int x,y;Node*next;};struct Control{char gap[0x2130];Node*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x205c];Control*objects;};struct Unit{int type;unsigned index;int id;unsigned mode;};struct Op{Game*game;Unit*object;Room*room;};struct Record{char gap[0x9c];unsigned frames;char tail[0xc8];};
void ChangeMode(Unit*,int); // 0x000000014027F320
Record* GetObject(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs equivalent actual168-byte object-record framecount9C prefix.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs equivalent ordinarygame/unit prefixes and full8-input event ABI.
struct HeapInit_1407D0100;HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct HeapAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
inline int Town(Room*r){if(!r)return 0;auto id=r->ext->level->id;switch(id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
inline bool Contains(Room*r,int x,int y){return x>=r->x&&x<r->x+r->w&&y>=r->y&&y<r->y+r->h;}
// 0x0000000140336CC0
void OBJECTS_InitFunction17_Waypoint(Op*p){auto control=p->game->objects;auto version=p->game->version;auto node=control->first;while(node){if(node->room==p->room||(p->room&&Contains(p->room,node->x,node->y))){if(!p->object||p->object->mode==0){ChangeMode(p->object,1);int classId=-1;if(p->object)classId=p->object->index;auto record=GetObject(version,classId);Event(p->game,p->object,1,p->game->frame+(record->frames>>8),nullptr,0,0,0);}sub_00000001407D0100();reinterpret_cast<HeapAllocator*>(g_0000000141D0B100)->Free(node);control->first=nullptr;return;}node=node->next;}if(Town(p->room))ChangeMode(p->object,2);}
