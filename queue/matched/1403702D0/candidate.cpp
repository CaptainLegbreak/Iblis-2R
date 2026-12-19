#include "D2Assert.h"
struct Room_1402AB0A0;
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x00000001402AB0A0
struct D2ActiveRoomStrc;struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(){} // non-original: typed deferred initialization preserves scalar box construction without a false byte-buffer GS classification.
};
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x00000001402AB2B0
// iblis: differs actual submitted2AB2B0 definition proves D2ActiveRoomStrc* and unsigned32 mask, overriding older opaque room/int declarations.
__forceinline unsigned short Check_1403702D0(D2ActiveRoomStrc* room,int x,int y,unsigned sx,unsigned sy,unsigned mask){
 if((int)sx<=1&&(int)sy<=1)return sub_00000001402AB0A0((Room_1402AB0A0*)room,x,y,mask);
 D2BoundingBoxStrc b;b.nLeft=x-(sx>>1);b.nRight=b.nLeft+sx-1;b.nBottom=y-(sy>>1);b.nTop=b.nBottom+sy-1;return sub_00000001402AB2B0(room,&b,mask);
}
struct Bounds_1403702D0 {int x,y,width,height;};struct Point_1403702D0 {int x,y;};
// Actual COLLISION_CheckMaskWithSizeXY inlined from D2Common D2Collision.cpp.
// 0x00000001403702D0
int sub_00000001403702D0(D2ActiveRoomStrc* room,Bounds_1403702D0* bounds,Point_1403702D0* point,int sx,int sy){
 D2_ASSERT(bounds);
 if(bounds->width<sx+2||bounds->height<sy+2)return 0;
 if((unsigned short)point->x<=bounds->x+1||(unsigned short)point->y<=bounds->y+1)return 0;
 if((unsigned short)point->x>=bounds->width-2+(bounds->x-sx)||(unsigned short)point->y>=bounds->height-2+(bounds->y-sy))return 0;
 if(Check_1403702D0(room,point->x,point->y,sx+7,sy+7,0xc01))return 0;
 if(Check_1403702D0(room,point->x,point->y,sx,sy,0x3f11))return 0;return 1;
}
