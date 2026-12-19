#include "D2Assert.h"
struct D2GameStrc;
struct Monster;
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;int mode;Monster* data;char pad18[0x9a];unsigned short token;char padB4[4];D2UnitStrc* related;char padC0[0x64];unsigned flags,flags2;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs Verified submitted 1403772D0 returns the found D2UnitStrc pointer; older void declarations omit its consumed return.
struct Target_14035EB80 {int nId;char pad4[0x298];int type,id;char pad2A4[4];D2UnitStrc* unit;char pad2B0[0x30];D2GameStrc* game;char pad2E8[0x228];unsigned flags;};
inline D2UnitStrc* Resolve(Target_14035EB80* target){D2_ASSERT(target);if(target->flags&1)return target->unit;if(!target->unit)return nullptr;auto unit=sub_00000001403772D0(target->game,target->type,target->id);if(!unit)target->unit=unit;return unit;}
struct D2ActiveRoomStrc{D2ActiveRoomStrc**adjacent;char pad8[0x38];int count;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// 0x000000014035D8A0
bool sub_000000014035D8A0(Target_14035EB80*client,D2UnitStrc*unit){if(!unit)return true;auto room=UNITS_GetRoom(Resolve(client));if(room){int count=room->count;auto adjacent=room->adjacent;auto unitRoom=UNITS_GetRoom(unit);for(int i=0;i<count;++i,++adjacent)if(unitRoom==*adjacent)return true;}return false;}
