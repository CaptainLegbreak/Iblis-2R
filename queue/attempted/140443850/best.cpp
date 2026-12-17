struct D2UnitStrc;struct D2ActiveRoomStrc;
struct Level{char _unk0x00[0x1F8];int id;};
struct RoomData{char _unk0x00[0x50];unsigned flags;char _unk0x54[0x3C];Level* level;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc** ppRoomList;char _unk0x08[0x10];RoomData* data;char _unk0x20[0x10];D2UnitStrc* updateHead;char _unk0x38[8];unsigned nNumRooms;char _unk0x44[4];int* dirty;char _unk0x50[4];unsigned flags;char _unk0x58[0x50];D2UnitStrc* pUnitFirst;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
int sub_00000001403B4750(void*,D2UnitStrc*,int*,int*); // 0x00000001403B4750
struct Position{int y,x;Position(){}~Position(){}};
// non-original: selected coordinate output reads retain observed memory consumption after successful output initialization; no new storage/alignment is introduced.
// Unit destination-level eligibility; canonical room/data/level layouts copied from generated verified Structs.h.
// 0x0000000140443850
int sub_0000000140443850(void* context,D2UnitStrc* unit){auto room=UNITS_GetRoom(unit);if(!room)return 0;Position position;if(!sub_00000001403B4750(context,unit,&position.x,&position.y))return 0;auto destination=sub_000000014029DA80(room,*static_cast<const volatile int*>(&position.x),*static_cast<const volatile int*>(&position.y));if(!destination)return 0;switch(destination->data->level->id){case 1:case 40:case 75:case 103:case 109:return 0;default:return 1;}}



