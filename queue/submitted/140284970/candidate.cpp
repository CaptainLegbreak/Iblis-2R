struct D2UnitStrc;
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level*level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx*extended;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
inline int LevelId(D2ActiveRoomStrc*r){return r?r->extended->level->id:0;}
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char pad8[0x1b5];unsigned char version;};
struct Record_14006CAE0{char pad[0x3d];unsigned char flags;};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
inline bool Town(D2ActiveRoomStrc*r){if(!r)return true;switch(r->extended->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// 0x0000000140284970
int sub_0000000140284970(D2UnitStrc*player,D2UnitStrc*unit){if(!player||player->dwUnitType!=0||!unit)return 0;switch(unit->dwUnitType){case 0:if(Town(UNITS_GetRoom(player))&&Town(UNITS_GetRoom(unit)))return 1;return 0;case 1:{auto r=sub_000000014006CAE0(player->version,unit->dwClassId);return r?r->flags&2:0;}default:return 0;}}
