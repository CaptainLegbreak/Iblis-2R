#include "D2Assert.h"
struct Room;struct Coord{int x,y;};struct Path{char gap[2];unsigned short x;char pad[2];unsigned short y;};struct StaticPath{char gap[0x10];Coord coord;};
struct Unit{unsigned type;char gap[0x34];union{Path*path;StaticPath*stat;};};
struct Game{char gap[0x106];unsigned char version;};struct Op{Game*game;Unit*object;Unit*player;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
Room*UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same source-known Unit/Room identities with consumed prefix only; actual helper remains opaque.
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
Room*FreeCoordinatesImpl(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x00000001402ACDB0
// Full actual Collisn.cpp1188 nine-slot helper contract; source wrapper1565 supplies nullfield/masks/50/1.
int sub_00000001403B4430(Game*,Unit*,Room*,int,int,int,Unit**,int,int,int); // 0x00000001403B4430
// iblis: differs same ten-slot ordinary portal entry as exact34DF00, consumed prefix views only.
struct Act{int town;char gap[0x88];};struct Tables{char gap[0x100];Act*acts;};struct D2DataTablesSlotStrc{Tables*t;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same sixteen-byte bank and actual Act table100/stride8C.
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int Town(unsigned char v,unsigned char act){auto tables=GetTables(v);return tables->acts[act].town;}
__forceinline void Coords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:*c=u->stat->coord;return;default:if(auto p=u->path){c->x=p->x;c->y=p->y;}else{c->x=0;c->y=0;}}}
__forceinline Room*FreeCoordinates(Room*r,Coord*c,int size,unsigned mask,int adjacent){return FreeCoordinatesImpl(r,c,nullptr,size,mask,mask,adjacent,50,1);}
// Complete primary ObjMode1605 and source-anchored shrine17. Dataset first callback formal is genuine modern dispatch, evenunused here.
// 0x00000001403E8CE0
void D2GAME_SHRINES_Portal(unsigned char unused,Op*op,void*record){Room*room=UNITS_GetRoom(op->player);Coord c;Coords(op->player,&c);unsigned char act=DATATBLS_GetActFromLevel(op->game->version,LevelId(room));int town=Town(op->game->version,act);if(FreeCoordinates(UNITS_GetRoom(op->player),&c,3,0x1c09,0))sub_00000001403B4430(op->game,op->player,room,c.x+5,c.y+5,town,nullptr,59,0,0);}


