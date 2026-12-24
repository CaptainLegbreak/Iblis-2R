#include "D2Assert.h"
struct D2GameStrc{char p0[0x106];unsigned char version;};
struct D2UnitStrc{int type;unsigned classId;int id,mode;char p10[0x150];D2UnitStrc* next;};
struct D2ActiveRoomStrc{char p0[0xA8];D2UnitStrc* first;};
struct D2TxtRecord_0000000140254330{char p0[0x134];int distance;char p138[0x30];};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
struct Unit;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_00000001404486B0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x00000001404486B0
// Non-original live record/unit/room prefixes for the observed nearby-player dispatch.
// 0x000000014038D3D0
void sub_000000014038D3D0(D2GameStrc* game,D2UnitStrc* unit){auto room=UNITS_GetRoom(unit);auto record=sub_0000000140254330(game->version,unit?unit->classId:~0U);D2_ASSERT(unit);D2_ASSERT(room);for(auto p=room->first;p;p=p->next)if(p->type==0 && p->mode!=17 && UNITS_GetDistanceToOtherUnit((D2UnitStrc*)((Unit*)unit), (D2UnitStrc*)p)<=record->distance+1)sub_00000001404486B0(game,unit,p,1);}

