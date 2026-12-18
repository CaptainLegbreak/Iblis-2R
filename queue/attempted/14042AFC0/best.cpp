#include "D2Assert.h"
struct Game;struct Coord{int x,y;};struct DynamicPath{unsigned short offsetX,x,offsetY,y;};struct StaticPath{char pad[0x10];Coord coords;};struct Unit{int type;char pad[0x34];union{DynamicPath* dynamic;StaticPath* stationary;};};
struct Level{char pad[0x1F8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx* roomEx;};
D2ActiveRoomStrc* Room(Unit*); // 0x000000014027EBF0
// iblis: differs equivalent source-known unit prefix/room pointer, opaque canonical UNITS_GetRoom entry retained unchanged.
int Portal(Game*,Unit*,D2ActiveRoomStrc*,int,int,int,Unit**,int,int,int); // 0x00000001403B4430
inline int LevelId(D2ActiveRoomStrc* r){return r->roomEx->level->id;}
// Primary Codex Units.cpp846 GetCoords; current static-coordinate aggregate view supported by exact27E790 GetLocalCoords helper.
inline void Coords(Unit* u,Coord* out){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:out->x=u->stationary->coords.x;out->y=u->stationary->coords.y;break;default:if(u->dynamic){out->x=u->dynamic->x;out->y=u->dynamic->y;}else{out->x=0;out->y=0;}break;}}
// Actual Codex a1q6.cpp674/00596490 ACT1Q6_UnitIterate_CreatePortalToTown: Catacombs4 level37 -> RogueEncampment1/class59. False compiledStoreTargetPosition hint rejected. Retail portal retains full tenth bypassslot0.
// 0x000000014042AFC0
int sub_000000014042AFC0(Game* game,Unit* unit,void* data){auto room=Room(unit);if(!room||LevelId(room)!=37)return 0;Coord coord;Coords(unit,&coord);Portal(game,unit,room,coord.x,coord.y,1,nullptr,59,0,0);return 1;}
