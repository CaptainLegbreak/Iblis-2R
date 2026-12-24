#include "D2Assert.h"
struct D2GameStrc;
struct Level{char pad00[0x1f8];int id;};
struct RoomEx{char pad00[0x90];Level* level;};
struct D2UnitStrc;
struct D2RoomCoordsStrc{int nX,nY,nWidth,nHeight;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc** ppAdjacent;char pad08[0x10];RoomEx* roomEx;char pad20[0x20];int nRooms;char pad44[0x3c];D2RoomCoordsStrc coords;char pad90[0x18];D2UnitStrc* pUnitFirst;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char pad08[0x30];void* path;char pad40[0x120];D2UnitStrc* pRoomNext;};
// iblis: differs Local views of the room, its level and the unit list used by this search.
int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x0000000140368A20
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
int sub_0000000140360FF0(D2UnitStrc*,void*,int); // 0x0000000140360FF0
// iblis: differs The caller tests the result, so it is read as an int here.
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
inline bool IsTown(D2ActiveRoomStrc* room){switch(room->roomEx->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
inline void GetRoomCoords(D2ActiveRoomStrc* room,D2RoomCoordsStrc* coords){if(room)*coords=room->coords;else *coords={};}
typedef void (*UnitCallback)(D2UnitStrc*,void*);
// Calls the callback for every unit within the radius around the unit's target point, skipping town rooms when flag 0x2000 is set.
// 0x0000000140361D30
int sub_0000000140361D30(D2GameStrc* game,int flags,D2UnitStrc* unit,int radius,UnitCallback callback,void* arg){
 if(!callback)return 0;
 int x,y;
 if(!sub_0000000140368A20(game,unit,&x,&y))return 0;
 D2ActiveRoomStrc* room=sub_0000000140255D60(UNITS_GetRoom(unit),x,y);
 if(!room)return 0;
 int count=room->nRooms;D2ActiveRoomStrc** rooms=room->ppAdjacent;
 int radius2=radius*radius;
 for(int i=0;i<count;++i){
  D2ActiveRoomStrc* adjacent=rooms[i];
  if((flags&0x2000)&&adjacent&&IsTown(adjacent))continue;
  D2RoomCoordsStrc coords;GetRoomCoords(adjacent,&coords);
  if(x+radius<coords.nX&&x-radius>coords.nX+coords.nWidth)continue;
  if(y+radius<coords.nY&&y-radius>coords.nY+coords.nHeight)continue;
  D2_ASSERT(adjacent);
  for(D2UnitStrc* target=adjacent->pUnitFirst;target;target=target->pRoomNext){
   int dy=Y(target)-y;int dx=X(target)-x;
   if(dy*dy+dx*dx<=radius2&&sub_0000000140360FF0(unit,target,flags))callback(target,arg);
  }
 }
 return 1;
}
