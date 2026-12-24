#include "D2Assert.h"
struct D2UnitStrc {int dwUnitType;unsigned int dwClassId;};
struct Unit;
struct D2ActiveRoomStrc;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
struct D2DrlgTileDataStrc {char pad00[0x18];unsigned int nFlags;char pad1C[0x14];D2DrlgTileDataStrc* pNext;};
struct D2LvlWarpTxt {char pad00[0x2C];unsigned int dwLevelId;};
struct D2RoomTileStrc {void* unknown00;D2RoomTileStrc* pNext;void* unknown10;D2DrlgTileDataStrc* pSelectedTiles;D2LvlWarpTxt* pLvlWarpTxtRecord;D2DrlgTileDataStrc* pUnselectedTiles;};
struct RoomData {char unknown00[0x78];D2RoomTileStrc* pRoomTiles;};
struct D2ActiveRoomStrc {char unknown00[0x18];RoomData* data;};
struct Layout_140125EE0 {unsigned int nFlags;};
extern Layout_140125EE0* g_0000000141C79070; // 0x0000000141C79070
struct sub_000000014002F440_Element {bool bEnabled;char pad01[3];int nType;unsigned int nUnitId;int unknown0C;};
extern sub_000000014002F440_Element g_0000000141D22FE0[]; // 0x0000000141D22FE0
// DRLGWARP_UpdateWarpRoomSelect from Codex D2Common/DRLG/DrlgWarp.cpp0066AB90, inlined by LTCG.
inline void DRLGWARP_UpdateWarpRoomSelect(RoomData* pDrlgRoom,int nLevelId) {
 for(D2RoomTileStrc* pRoomTile=pDrlgRoom->pRoomTiles;pRoomTile;pRoomTile=pRoomTile->pNext) {
  if(pRoomTile->pLvlWarpTxtRecord->dwLevelId==nLevelId) {
   if(pRoomTile->pSelectedTiles) {
    for(D2DrlgTileDataStrc* i=pRoomTile->pSelectedTiles;i;i=i->pNext)i->nFlags&=0xFFFFFFF7;
    for(D2DrlgTileDataStrc* i=pRoomTile->pUnselectedTiles;i;i=i->pNext)i->nFlags|=8;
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
  D2UnitStrc* unit=(D2UnitStrc*)CLIENT_FindUnit(g_0000000141D22FE0[nIndex].nUnitId,5);
  if(unit) {
   unsigned int id=unit->dwClassId;D2ActiveRoomStrc* room=UNITS_GetRoom(unit);D2_ASSERT(room);
   DRLGWARP_UpdateWarpRoomSelect(room->data,id);
   D2_ASSERT(g_0000000141C79070);g_0000000141C79070->nFlags|=1;
  }
 }
 g_0000000141D22FE0[nIndex].bEnabled=false;
 }
}
