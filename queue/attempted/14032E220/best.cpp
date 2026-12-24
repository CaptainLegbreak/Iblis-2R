// Fullprimary SUnit.cpp1485 AreUnitsHostile, corroborated complete398940 caller. Modern local player-town guards retained; all four ordinary APIs opaque unchanged.
struct D2GameStrc;struct D2UnitStrc;
struct AiControl{char gap[0x60];D2GameStrc*game;int ownerId,ownerType;};
struct MonsterData{char gap[0x38];AiControl*ai;};
struct D2UnitStrc{int dwUnitType;char gap4[12];MonsterData*monster;char gap18[0xD0];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx;};
struct Level{char gap[0x1F8];int id;};struct Room2{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];Room2*room2;};
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
D2UnitStrc*sub_000000014032BC80(D2GameStrc*,int,int); // 0x14032BC80
struct Node_1403331D0{int id;unsigned flags;};
Node_1403331D0*sub_00000001403331D0(D2UnitStrc*,D2UnitStrc*); // 0x1403331D0
int sub_000000014020FD60(D2UnitStrc*,D2UnitStrc*); // 0x14020FD60
// Fullprimary AiGeneral509 GetMinionOwner +actual modernowner fields60/68/6C.
__forceinline AiControl*GetAi(D2UnitStrc*u){if(!u||u->dwUnitType!=1)return nullptr;auto data=u->monster;if(!data)return nullptr;return data->ai;}
inline D2UnitStrc*MinionOwner(D2UnitStrc*u){const int kind=u?u->dwUnitType:6;if(kind!=1)return nullptr;auto ai=GetAi(u);if(!ai)return nullptr;if(!ai->game)return nullptr;return sub_000000014032BC80(ai->game,ai->ownerType,ai->ownerId);}
__forceinline D2UnitStrc*MissileOwner(D2GameStrc*g,D2UnitStrc*u){if(!u||!(u->flagsEx&0x400))return nullptr;return sub_000000014032BC80(g,u->ownerType,u->ownerId);}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->dwUnitType;}
// Complete primary Dungeon level-town predicate (five classic level IDs), inlined into modern guard.
inline bool Town(D2ActiveRoomStrc*r){switch(r->room2->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// 0x14032E220
int SUNIT_AreUnitsHostile(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*target){if(u){D2UnitStrc*owner=nullptr;if(u->dwUnitType==1)owner=MinionOwner(u);else if(u->dwUnitType==3)owner=MissileOwner(g,u);if(owner)u=owner;}auto i=target;while(Type(i)==1){auto owner=MinionOwner(i);if(!owner||owner==i)break;i=owner;}if(!u||u==i)return 0;
 if(u->dwUnitType==0){auto room=UNITS_GetRoom(u);if(!room||Town(room))return 0;}auto room=UNITS_GetRoom(i);if(!room)return 0;if(i&&i->dwUnitType==0&&Town(room))return 0;
 if(u->dwUnitType==0&&i&&i->dwUnitType==0){auto list=sub_00000001403331D0(u,i);return list?(list->flags&8):0;}return sub_000000014020FD60(u,i)==0;}
