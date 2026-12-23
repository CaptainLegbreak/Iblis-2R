// iblis: std:c++17
#include "D2Assert.h"
// Actual primary SkillMonst.cpp473 SrvSt44_MaggotUp, anchoredskill-start table ordinal44.
struct Unit;struct Room;
struct Path{unsigned short pad0,x,pad4,y;char pad8[8];int staticX,staticY;};
struct Unit{unsigned type;char pad4[0x34];Path*path;char pad40[0xe4];unsigned flags;};struct Game;
struct Grid{int x,y,width,height;char pad10[0x10];unsigned short*mask;};
struct Room{char pad[0x38];Grid*grid;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs actual Unit/Room prefix projections of established ordinary unit room getter.
int Teleport(Game*,Unit*,Room*,int,int,int,int); // 0x000000014037A5F0
// iblis: differs this caller tests the result
void sub_00000001402ACB80(Room*,int,int,unsigned); // 0x00000001402ACB80
// iblis: differs complete same Room pointer projection of actual cross-mask helper.
Room* COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x000000014029DA80
// iblis: differs same physical Room prefix of verified D2ActiveRoomStrc.
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Unit*u){switch(static_cast<int>(u->type)){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(Unit*u){switch(static_cast<int>(u->type)){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
// Full primary Collisn.cpp1651 pattern1 plus verified2ACB80 cross and ordinary cell-mask body.
inline void SetPattern(Room*room,int x,int y){sub_00000001402ACB80(room,x,y,0x1000);room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(room){auto grid=room->grid;if(grid&&grid->mask){x-=grid->x;y-=grid->y;y*=grid->width;grid->mask[static_cast<long long>(y)+x]|=0x1000;}}}
// 0x0000000140475B40
int sub_0000000140475B40(Game*g,Unit*u,int skill,int level){if(!Teleport(g,u,UNITS_GetRoom(u),X(u),Y(u),0,0))return 0;u->flags|=14;int nY = Y(u);
SetPattern(UNITS_GetRoom(u),X(u),nY);return 1;}
