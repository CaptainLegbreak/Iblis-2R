#include "D2Assert.h"
struct D2UnitStrc {int dwUnitType;unsigned int dwClassId;};
struct Unit;
struct D2ActiveRoomStrc;
Unit* sub_0000000140067470(int,int); // 0x0000000140067470
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
struct D2DrlgTileDataStrc {char pad00[0x18];unsigned int dwFlags;char pad1C[0x14];D2DrlgTileDataStrc* pNext;};
struct D2LvlWarpTxt {char pad00[0x2C];unsigned int dwLevelId;};
struct D2RoomTileStrc {void* unknown00;D2RoomTileStrc* pNext;void* unknown10;D2DrlgTileDataStrc* pSelectedTiles;D2LvlWarpTxt* pLvlWarpTxtRecord;D2DrlgTileDataStrc* pUnselectedTiles;};
struct RoomData {char unknown00[0x78];D2RoomTileStrc* pRoomTiles;};
struct D2ActiveRoomStrc {char unknown00[0x18];RoomData* data;};
struct Layout_140125EE0 {unsigned int dwFlags;};
extern Layout_140125EE0* g_0000000141C79070; // 0x0000000141C79070
struct sub_000000014002F440_Element {bool bEnabled;char pad01[3];int nType;unsigned int nUnitId;int unknown0C;};
extern sub_000000014002F440_Element g_0000000141D22FE0[]; // 0x0000000141D22FE0
// DRLGWARP_UpdateWarpRoomSelect from Codex D2Common/DRLG/DrlgWarp.cpp0066AB90, inlined by LTCG.
inline void DRLGWARP_UpdateWarpRoomSelect(RoomData* pDrlgRoom,int nLevelId) {
 for(D2RoomTileStrc* pRoomTile=pDrlgRoom->pRoomTiles;pRoomTile;pRoomTile=pRoomTile->pNext) {
  if(pRoomTile->pLvlWarpTxtRecord->dwLevelId==nLevelId) {
   if(pRoomTile->pSelectedTiles) {
    for(D2DrlgTileDataStrc* i=pRoomTile->pSelectedTiles;i;i=i->pNext)i->dwFlags&=0xFFFFFFF7;
    for(D2DrlgTileDataStrc* i=pRoomTile->pUnselectedTiles;i;i=i->pNext)i->dwFlags|=8;
   }
   return;
  }
 }
}
// Updates linked tile flags for the pending tile unit, marks the global state dirty, and clears the pending slot.
// 0x00000001400E98D0
void sub_00000001400E98D0(unsigned int nIndex) {
 if(g_0000000141D22FE0[nIndex].bEnabled) {
 if(g_0000000141D22FE0[nIndex].nType==5) {
  D2UnitStrc* unit=(D2UnitStrc*)sub_0000000140067470(g_0000000141D22FE0[nIndex].nUnitId,5);
  if(unit) {
   unsigned int id=unit->dwClassId;D2ActiveRoomStrc* room=UNITS_GetRoom(unit);D2_ASSERT(room);
   DRLGWARP_UpdateWarpRoomSelect(room->data,id);
   D2_ASSERT(g_0000000141C79070);g_0000000141C79070->dwFlags|=1;
  }
 }
 g_0000000141D22FE0[nIndex].bEnabled=false;
 }
}
