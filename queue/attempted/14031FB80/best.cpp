#include <string.h>
struct Coords_14031FB80 {int x,y,width,height;};
struct D2ActiveRoomStrc {char p0[0x80];Coords_14031FB80 coords;};
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
struct Room_140263330;
unsigned short sub_0000000140263330(Room_140263330*,int,int,int); // 0x0000000140263330
struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(){} // non-original: deferred scalar initialization, all fields written before opaque query.
};
unsigned short sub_0000000140263540(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
// iblis: differs actual submitted definition proves unsigned32 mask and D2ActiveRoom pointer rather than older weak int/room declarations.
inline void GetCoords_14031FB80(D2ActiveRoomStrc* p,Coords_14031FB80* out){if(p)*out=p->coords;else memset(out,0,sizeof *out);}
__forceinline unsigned short Check_14031FB80(D2ActiveRoomStrc* room,int x,int y,unsigned size,unsigned mask){if((int)size<=1)return sub_0000000140263330((Room_140263330*)room,x,y,mask);D2BoundingBoxStrc b;b.nLeft=x-(size>>1);b.nRight=(b.nLeft-1)+size;b.nBottom=y-(size>>1);b.nTop=b.nBottom+(size-1);return sub_0000000140263540(room,&b,mask);}
struct Point_14031FB80 {int x,y;};
// D2MOO Quests.cpp QUESTS_GetFreePosition, retail adds unused game slot and returns room using found room2.
// 0x000000014031FB80
void sub_000000014031FB80(void*,D2ActiveRoomStrc* room,Point_14031FB80* point,unsigned size,unsigned mask,D2ActiveRoomStrc** out){
 Point_14031FB80 center;center.x=point->x-(size>>1);center.y=point->y-(size>>1);Coords_14031FB80 coords;GetCoords_14031FB80(room,&coords);Point_14031FB80 pos;pos.x=center.x;int j=1;
 for(int i=-1;i>-100;--i){for(int y=j;y>i;y-=2){pos.y=y+center.y;auto room1=room;if(pos.y<coords.y||pos.y>=coords.y+coords.height)room1=sub_0000000140255D60(room,pos.x,pos.y);
 if(room1){for(int x=i;x<j;x+=2){GetCoords_14031FB80(room1,&coords);pos.x=x+center.x;auto room2=room1;
 // Retail still tests pos.y here; preserve the source bug explicitly documented in D2MOO.
 if(pos.x<coords.x||pos.y>=coords.x+coords.width)room2=sub_0000000140255D60(room1,pos.x,pos.y);
 if(room2&&!Check_14031FB80(room2,pos.x,pos.y,2*size+1,mask)&&(unsigned)pos.x>=(unsigned)coords.x&&(unsigned)pos.x<(unsigned)(coords.x+coords.width)&&(unsigned)pos.y>=(unsigned)coords.y&&(unsigned)pos.y<(unsigned)(coords.y+coords.height)){
 point->x=(size>>1)+pos.x;point->y=(size>>1)+pos.y;*out=sub_0000000140255D60(room2,point->x,point->y);return;}}}}
 ++j;}*out=nullptr;
}
