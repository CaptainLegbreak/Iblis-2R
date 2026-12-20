// Complete primary Drlg.cpp826 and Dungeon.cpp416; ordinary room allocation/collision setup.
#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
struct Room;struct RoomEx;struct Act;
struct Seed{unsigned low,high;};
struct Rect{int x,y,width,height;};
struct Coords{int subX,subY,subWidth,subHeight,tileX,tileY,tileWidth,tileHeight;};
struct Tiles{char gap0[8];unsigned long long walls;char gap10[0x18];unsigned long long floors;};
struct Grid{char gap0[0x20];Tiles tiles;};
struct RoomEx{char gap0[0x30];Seed seed;char gap38[0x18];unsigned flags;char gap54[4];Room*room;Rect rect;char gap70[0x18];Grid*grid;char gap90[0x10];unsigned otherFlags;};
struct Act{char gap0[0x18];Room*first;char gap20[0x58];void(*callback)(Room*);char gap80[4];int pending;};
struct Drlg{char gap0[0x858];Act*act;};
struct Room{char gap0[8];Tiles*tiles;char gap10[8];RoomEx*extra;char gap20[0x28];Act*act;char gap50[4];unsigned flags;char gap58[0x18];void*state70;unsigned long long state78;Coords coords;Seed seed;char gapA8[8];Room*next;};
static_assert(sizeof(Room)==0xB8,"actual room extent through nextB0");
struct D2AllocatorStrc{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);};
extern char g_0000000141D0B100[]; // 0x141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
void sub_000000014023C440(Room*); // 0x14023C440
void sub_00000001402AAEC0(Room*); // 0x1402AAEC0
inline unsigned long long Roll(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
__forceinline Room* AllocRoom(Act*a,RoomEx*r,Coords*c,Tiles*t,int seed,unsigned flags){D2_ASSERT(a);sub_00000001407D0100();auto room=(Room*)reinterpret_cast<D2AllocatorStrc*>(g_0000000141D0B100)->Alloc(sizeof(Room),16);memset(room,0,sizeof(Room));room->flags=flags;room->seed.low=seed;room->seed.high=666;
// Inferred modern local initialization observed in this target: both actual bookkeeping words cleared, semantic names unknown.
room->state70=nullptr;room->state78=0;room->extra=r;room->coords=*c;room->tiles=t;room->next=a->first;a->first=room;a->pending=1;room->act=a;r->room=room;sub_000000014023C440(room);sub_00000001402AAEC0(room);if(a->callback)a->callback(room);return room;}
// 0x140258E00
void DRLG_CreateRoomForRoomEx(Drlg*d,RoomEx*r){Coords c={};c.tileX=r->rect.x;c.tileY=r->rect.y;c.tileWidth=r->rect.width;c.tileHeight=r->rect.height;c.subX=c.tileX*5;c.subY=c.tileY*5;c.subWidth=c.tileWidth*5;c.subHeight=c.tileHeight*5;auto tiles=&r->grid->tiles;if(tiles->walls||tiles->floors){unsigned flags=0;if(r->flags&0x40000)flags=4;else if(r->otherFlags&1)flags=1;r->room=AllocRoom(d->act,r,&c,tiles,(int)Roll(&r->seed),flags);}}
