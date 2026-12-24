#include "D2Assert.h"
struct D2GameStrc;struct D2ItemDropStrc;struct D2UnitStrc;
struct Point{int x,y;};
struct Path{unsigned short fractionX,x,fractionY,y;char p8[8];Point coords;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x28];Path*path;char p40[0x98];D2GameStrc*game;char pE0[0x38];unsigned dropCode;char p11C[0xA1];unsigned char version;};
struct D2GameStrc{char p0[0x104];unsigned char difficulty,p105,version;char p107[0x69];unsigned frame;};
struct Level{char p0[0x1F8];int id;};
struct RoomEx{char p0[0x90];Level*level;};
struct D2ActiveRoomStrc{char p0[0x18];RoomEx*roomEx;};
struct ObjectRecord{char p0[0x9C];unsigned frame1;char pA0[0x5F];unsigned char mode1;};
struct Op{D2GameStrc*game;D2UnitStrc*object;D2UnitStrc*player;void*control;int index;};
extern const unsigned HealthCodes[4]; // 0x0000000141732260
extern const unsigned ManaCodes[4]; // 0x0000000141732250
ObjectRecord*GetObject(unsigned char,unsigned); // 0x000000014029C050
void*sub_00000001403EECE0(Op*,int); // 0x00000001403EECE0
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
D2UnitStrc*sub_000000014032CE10(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x000000014032CE10
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline D2GameStrc*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
__forceinline int LevelId(D2ActiveRoomStrc*r){if(r)return r->roomEx->level->id;return 0;}
__forceinline void Coords(D2UnitStrc*u,Point*p){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:p->x=u->path->coords.x;p->y=u->path->coords.y;break;default:if(u->path){p->x=u->path->x;p->y=u->path->y;}else{p->x=0;p->y=0;}break;}}
__forceinline unsigned HealthCode(D2UnitStrc*u){auto room=UNITS_GetRoom(u);D2_ASSERT(room);unsigned char index=DATATBLS_GetActFromLevel(Version(u),LevelId(room));auto game=GetGame(u);if(game&&game->difficulty>0)index+=2;if(index>=4)return 0x20347068;return HealthCodes[index];}
__forceinline unsigned ManaCode(D2UnitStrc*u){auto room=UNITS_GetRoom(u);D2_ASSERT(room);unsigned char index=DATATBLS_GetActFromLevel(Version(u),LevelId(room));auto game=GetGame(u);if(game&&game->difficulty>0)index+=2;if(index>=4)return 0x2034706D;return ManaCodes[index];}
__forceinline void SetCode(D2UnitStrc*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
// Complete primary ObjMode.cpp2291..2344, Items.cpp2005/2026 potion getters and four-entry source arrays3835..3841, SUnit1327 game getter, Units846 coords.
// Modern actual inventory: nine retail assertions; all remain. Fixed four-entry globals identified by complete source roles and bounded index; no static data read.
// Source classic final targetable-flag store is absent the complete modern target; no ChangeAnimMode implementation or side effects inferred.
// Both two-input ChestTC calls, all seven DropAtUnit inputs and all eight Event inputs retained, including source unused Drop null/type-1.
// 0x00000001403E7620
void OBJMODE_OpenTowerChest(Op*op){if(!op->object||op->object->mode==0){auto row=GetObject(op->game->version,op->index);Point coords;Coords(op->object,&coords);
 sub_00000001403EECE0(op,4);sub_00000001403EECE0(op,4);sub_00000001403EECE0(op,4);
 unsigned code=HealthCode(op->object);D2_ASSERT(code);SetCode(op->object,code);int level;
 sub_000000014032CE10(op->game,op->object,2,&level,nullptr,-1,1);sub_000000014032CE10(op->game,op->object,2,&level,nullptr,-1,1);
 code=ManaCode(op->object);D2_ASSERT(code);SetCode(op->object,code);
 sub_000000014032CE10(op->game,op->object,2,&level,nullptr,-1,1);sub_000000014032CE10(op->game,op->object,2,&level,nullptr,-1,1);
 if(row->mode1){UNITS_ChangeAnimMode(op->object,1);Event(op->game,op->object,1,(row->frame1>>8)+op->game->frame+1,nullptr,0,0,0);}else UNITS_ChangeAnimMode(op->object,2);
}}
