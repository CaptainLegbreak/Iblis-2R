#include "D2Assert.h"
struct D2UnitStrc {int dwUnitType;unsigned int dwClassId;};
struct Unit;
struct D2ActiveRoomStrc;
Unit* sub_000000014006DD30(int,int); // 0x000000014006DD30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct D2DrlgTileDataStrc {char pad00[0x18];unsigned int dwFlags;char pad1C[0x14];D2DrlgTileDataStrc* pNext;};
struct D2LvlWarpTxt {char pad00[0x2C];unsigned int dwLevelId;};
struct D2RoomTileStrc {void* unknown00;D2RoomTileStrc* pNext;void* unknown10;D2DrlgTileDataStrc* pSelectedTiles;D2LvlWarpTxt* pLvlWarpTxtRecord;D2DrlgTileDataStrc* pUnselectedTiles;};
struct RoomData {char unknown00[0x78];D2RoomTileStrc* pRoomTiles;};
struct D2ActiveRoomStrc {char unknown00[0x18];RoomData* data;};
struct Layout_140151020 {unsigned int dwFlags;};
extern Layout_140151020* g_0000000141D68290; // 0x0000000141D68290
// iblis: differs only the shared layout flags at offset0 are used by this partial view
struct sub_000000014002F5E0_Element {bool bEnabled;char pad01[3];int nType;unsigned int nUnitId;int unknown0C;};
extern sub_000000014002F5E0_Element g_0000000141E12220[]; // 0x0000000141E12220
// iblis: differs pending-slot typed view names the observed enabled/type/id fields in each16-byte entry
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
// 0x00000001401073B0
void sub_00000001401073B0(unsigned int nIndex) {
 if(g_0000000141E12220[nIndex].bEnabled) {
 if(g_0000000141E12220[nIndex].nType==5) {
  D2UnitStrc* unit=(D2UnitStrc*)sub_000000014006DD30(g_0000000141E12220[nIndex].nUnitId,5);
  if(unit) {
   unsigned int id=unit->dwClassId;D2ActiveRoomStrc* room=UNITS_GetRoom(unit);D2_ASSERT(room);
   DRLGWARP_UpdateWarpRoomSelect(room->data,id);
   D2_ASSERT(g_0000000141D68290);g_0000000141D68290->dwFlags|=1;
  }
 }
 g_0000000141E12220[nIndex].bEnabled=false;
 }
}
