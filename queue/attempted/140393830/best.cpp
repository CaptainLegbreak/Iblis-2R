// argument 4 of D2GAME_DropWeapon (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"
struct Room;
struct Coord{int x,y;};
struct Path{char gap[2];unsigned short x;char gap4[2];unsigned short y;};
struct StaticPath{char gap[0x10];Coord coord;};
struct D2UnitStrc{int type,classId,id;unsigned mode;char gap10[0x28];union{Path*path;StaticPath*fixed;};};
struct Game{char gap[0x106];unsigned char version;};
struct Op{Game*game;D2UnitStrc*object;D2UnitStrc*player;};
Room* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
// iblis: differs same opaque ordinary Room identity and actual Unit prefix, oneformal unchanged.
void ChangeMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs same actual ordinary Unit prefix, both formals retained.
void* D2GAME_DropWeapon(Game*,Room*,Coord*,int,int); // 0x00000001402E3830

// Full primary Items.cpp DropArmor/DropWeapon actual sixformals retained, middle defaults -1/0 not omitted.
__forceinline unsigned Mode(D2UnitStrc*u){return u?u->mode:0;}
__forceinline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
__forceinline void Coords(D2UnitStrc*u,Coord*out){D2_ASSERT(u);switch(Type(u)){case 2:case 4:case 5:*out=u->fixed->coord;return;default:if(u->path){auto path=u->path;out->x=path->x;out->y=path->y;}else {out->x=0;out->y=0;}}}
// Full primary ObjMode.cpp3125/3145; current version3 passes actual source object to the unchanged opaque drop helper.
// Modern post-mode setter invariant is asserted; older targetable flag mutation is absent in this source-identified current caller.
// 0x0000000140393830
int OBJECTS_OperateFunction_WeaponRack(Op*op,int operate){auto object=op->object;if(Mode(object))return 0;Coord pos;Coords(object,&pos);auto version=op->game->version;auto room=UNITS_GetRoom(object);D2GAME_DropWeapon(op->game,room,&pos,0,0);ChangeMode(op->object,2);D2_ASSERT(op->object&&op->object->mode!=0);return 1;}



