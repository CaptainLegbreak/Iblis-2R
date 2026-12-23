#include "D2Assert.h"
// Non-original partial region prefix and two-coordinate value view.
struct Region{char pad[0x70];void* context;};struct D2ActiveRoomStrc;struct Room;struct Coord;struct Point{int x,y;};
// noalias (non-original) on these two: the link had their bodies and knew what they leave alone.
__declspec(noalias) D2ActiveRoomStrc* sub_00000001402E5F60(void*,void*,int,int,int*,int*); // 0x00000001402E5F60
__declspec(noalias) Room* FreeCoordinatesImpl(Room*,Coord*,Coord*,int,unsigned int,unsigned int,int,int,int); // 0x00000001402ACDB0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// 0x000000014023C720
D2ActiveRoomStrc* sub_000000014023C720(void* game,Region* region,int a,int b,int* x,int* y,int radius){
 D2_ASSERT(region);int tileX=0,tileY=0;auto room=sub_00000001402E5F60(game,region->context,a,b,&tileX,&tileY);if (room) { 
 Point point={5*tileX+3,5*tileY+3};D2_ASSERT(FreeCoordinatesImpl(reinterpret_cast<Room*>(room),reinterpret_cast<Coord*>(&point),nullptr,radius,0x1c09,0x1c09,0,50,1));*x=point.x;*y=point.y;return COLLISION_GetRoomBySubTileCoordinates(room,*x,*y); } return nullptr;
}
