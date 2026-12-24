#include "D2Assert.h"
// Non-original partial region prefix and two-coordinate value view.
struct Region{char pad[0x70];void* context;};struct D2ActiveRoomStrc;struct Point{int x,y;};
__declspec(noalias) D2ActiveRoomStrc* sub_000000014029E150(void*,void*,int,int,int*,int*); // 0x000000014029E150
__declspec(noalias) D2ActiveRoomStrc* sub_0000000140265040(D2ActiveRoomStrc*,Point*,int,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
// 0x00000001401F75B0
D2ActiveRoomStrc* sub_00000001401F75B0(void* game,Region* region,int a,int b,int* x,int* y,int radius){
 D2_ASSERT(region);int tileX=0,tileY=0;auto room=sub_000000014029E150(game,region->context,a,b,&tileX,&tileY);if (room) { 
 Point point={5*tileX+3,5*tileY+3};D2_ASSERT(sub_0000000140265040(room,&point,0,radius,0x1c09,0x1c09,0,50,1));*x=point.x;*y=point.y;return sub_0000000140255D60(room,*x,*y); } return nullptr;
}
