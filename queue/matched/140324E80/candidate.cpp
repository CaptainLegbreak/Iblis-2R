#include "D2Assert.h"
struct Room_140263330;
unsigned short sub_0000000140263330(Room_140263330*,int,int,int); // 0x0000000140263330
struct D2ActiveRoomStrc;struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(){} // non-original: typed deferred initialization preserves scalar box construction without a false byte-buffer GS classification.
};
unsigned short sub_0000000140263540(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
// iblis: differs actual submitted2AB2B0 definition proves D2ActiveRoomStrc* and unsigned32 mask, overriding older opaque room/int declarations.
__forceinline unsigned short Check_140324E80(D2ActiveRoomStrc* room,int x,int y,unsigned sx,unsigned sy,unsigned mask){
 if((int)sx<=1&&(int)sy<=1)return sub_0000000140263330((Room_140263330*)room,x,y,mask);
 D2BoundingBoxStrc b;b.nLeft=x-(sx>>1);b.nRight=b.nLeft+sx-1;b.nBottom=y-(sy>>1);b.nTop=b.nBottom+sy-1;return sub_0000000140263540(room,&b,mask);
}
struct Bounds_140324E80 {int x,y,width,height;};struct Point_140324E80 {int x,y;};
// Actual COLLISION_CheckMaskWithSizeXY inlined from D2Common D2Collision.cpp.
// 0x0000000140324E80
int sub_0000000140324E80(D2ActiveRoomStrc* room,Bounds_140324E80* bounds,Point_140324E80* point,int sx,int sy){
 D2_ASSERT(bounds);
 if(bounds->width<sx+2||bounds->height<sy+2)return 0;
 if((unsigned short)point->x<=bounds->x+1||(unsigned short)point->y<=bounds->y+1)return 0;
 if((unsigned short)point->x>=bounds->width-2+(bounds->x-sx)||(unsigned short)point->y>=bounds->height-2+(bounds->y-sy))return 0;
 if(Check_140324E80(room,point->x,point->y,sx+7,sy+7,0xc01))return 0;
 if(Check_140324E80(room,point->x,point->y,sx,sy,0x3f11))return 0;return 1;
}
