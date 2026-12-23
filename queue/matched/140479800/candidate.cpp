#include "D2Assert.h"
// Ordinary source-anchored skill table14164C9F0. Complete primary SkillMonst.cpp.
struct D2GameStrc{char p[0x106];unsigned char version;};
struct Room_1402AB0A0;using D2ActiveRoomStrc=Room_1402AB0A0;struct D2UnitStrc;
struct Skill{char p[0x14];int flags;};struct Skills{char p[0x18];Skill*used;};
struct AiControl{char p[0x60];D2GameStrc*game;int ownerId,ownerType;};struct Monster{char p[0x38];AiControl*ai;};
struct D2UnitStrc{int type,classId;char p8[8];Monster*monster;char p18[0x4C-0x18];int frame,sequence;char p54[0x100-0x54];Skills*skills;char p108[0x128-0x108];unsigned flagsEx;};
struct SkillRecord{char p[0x190];int calc0,calc1;};
int sub_000000014027DA70(D2UnitStrc*); // 0x14027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x14027DAD0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
Room_1402AB0A0* COLLISION_GetRoomBySubTileCoordinates(Room_1402AB0A0*,int,int); // 0x14029DA80
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs true submitted function returns the located unit; weak void majority declarations discard that result.
int Teleport(D2GameStrc*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,int); // 0x14037A5F0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
inline AiControl* Ai(D2UnitStrc*u){if(!u||u->type!=1)return nullptr;auto data=u->monster;if(!data)return nullptr;return data->ai;}
inline D2UnitStrc* MinionOwner(D2UnitStrc*u){const int unitType=u?u->type:6;if(unitType!=1)return nullptr;auto ai=Ai(u);if(!ai)return nullptr;auto game=ai->game;if(!game)return nullptr;int type=ai->ownerType;int id=ai->ownerId;return sub_00000001403772D0(game,type,id);}
// Full primary SkillMonst.cpp1633. Current first-point wrappers take Unit*, with matched actual definitions; source path dereference was inlined into those wrappers.
// 0x140479800
int MonTeleport(D2GameStrc*g,D2UnitStrc*u,int,int){int x=sub_000000014027DA70(u);int y=sub_000000014027DAD0(u);auto room=UNITS_GetRoom(u);room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!room){auto owner=MinionOwner(u);if(owner)room=UNITS_GetRoom(owner);}if(!Teleport(g,u,room,x,y,0,0))return 0;sub_00000001402AA2B0(u);if(u)u->flagsEx|=0x10000;return 1;}
