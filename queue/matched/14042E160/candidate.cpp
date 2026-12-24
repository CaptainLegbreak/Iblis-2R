#include "D2Assert.h"
// Ordinary source-anchored skill table14164C9F0. Complete primary SkillMonst.cpp.
struct D2GameStrc{char p[0x106];unsigned char version;};
struct Room_140263330;using D2ActiveRoomStrc=Room_140263330;struct D2UnitStrc;
struct Skill{char p[0x14];int flags;};struct Skills{char p[0x18];Skill*used;};
struct AiControl{char p[0x60];D2GameStrc*game;int ownerId,ownerType;};struct Monster{char p[0x30];AiControl*ai;};
struct D2UnitStrc{int type,classId;char p8[8];Monster*monster;char p18[0x4C-0x18];int frame,sequence;char p54[0x100-0x54];Skills*skills;char p108[0x128-0x108];unsigned flagsEx;};
struct SkillRecord{char p[0x190];int calc0,calc1;};
int sub_0000000140236BE0(D2UnitStrc*); // 0x140236BE0
int sub_0000000140236C40(D2UnitStrc*); // 0x140236C40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
Room_140263330* COLLISION_GetRoomBySubTileCoordinates(Room_140263330*,int,int); // 0x140255D60
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x14032BC80
// iblis: differs true submitted function returns the located unit; weak void majority declarations discard that result.
int Teleport(D2GameStrc*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,int); // 0x14032EF00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140262540(D2UnitStrc*); // 0x140262540
inline AiControl* Ai(D2UnitStrc*u){if(!u||u->type!=1)return nullptr;auto data=u->monster;if(!data)return nullptr;return data->ai;}
inline D2UnitStrc* MinionOwner(D2UnitStrc*u){const int unitType=u?u->type:6;if(unitType!=1)return nullptr;auto ai=Ai(u);if(!ai)return nullptr;auto game=ai->game;if(!game)return nullptr;int type=ai->ownerType;int id=ai->ownerId;return sub_000000014032BC80(game,type,id);}
// Full primary SkillMonst.cpp1633. Current first-point wrappers take Unit*, with matched actual definitions; source path dereference was inlined into those wrappers.
// 0x14042E160
int MonTeleport(D2GameStrc*g,D2UnitStrc*u,int,int){int x=sub_0000000140236BE0(u);int y=sub_0000000140236C40(u);auto room=UNITS_GetRoom(u);room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!room){auto owner=MinionOwner(u);if(owner)room=UNITS_GetRoom(owner);}if(!Teleport(g,u,room,x,y,0,0))return 0;sub_0000000140262540(u);if(u)u->flagsEx|=0x10000;return 1;}
