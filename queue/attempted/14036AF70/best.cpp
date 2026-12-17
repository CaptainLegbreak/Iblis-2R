#include <string.h>
struct Coords_14036AF70 {int x,y,width,height;};
struct D2ActiveRoomStrc {char p0[0x80];Coords_14036AF70 coords;};
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
struct Room_1402AB0A0;
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x00000001402AB0A0
struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(){} // non-original: deferred scalar initialization, all fields written before opaque query.
};
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x00000001402AB2B0
// iblis: differs actual submitted definition proves unsigned32 mask and D2ActiveRoom pointer rather than older weak int/room declarations.
inline void GetCoords_14036AF70(D2ActiveRoomStrc* p,Coords_14036AF70* out){if(p)*out=p->coords;else memset(out,0,sizeof *out);}
__forceinline unsigned short Check_14036AF70(D2ActiveRoomStrc* room,int x,int y,unsigned size,unsigned mask){if((int)size<=1)return sub_00000001402AB0A0((Room_1402AB0A0*)room,x,y,mask);D2BoundingBoxStrc b;b.nLeft=x-(size>>1);b.nRight=(b.nLeft-1)+size;b.nBottom=y-(size>>1);b.nTop=b.nBottom+(size-1);return sub_00000001402AB2B0(room,&b,mask);}
struct Point_14036AF70 {int x,y;};
// D2MOO Quests.cpp QUESTS_GetFreePosition, retail adds unused game slot and returns room using found room2.
// 0x000000014036AF70
void sub_000000014036AF70(void*,D2ActiveRoomStrc* room,Point_14036AF70* point,unsigned size,unsigned mask,D2ActiveRoomStrc** out){
 Point_14036AF70 center;center.x=point->x-(size>>1);center.y=point->y-(size>>1);Coords_14036AF70 coords;GetCoords_14036AF70(room,&coords);Point_14036AF70 pos;pos.x=center.x;int j=1;
 for(int i=-1;i>-100;--i){for(int y=j;y>i;y-=2){pos.y=y+center.y;auto room1=room;if(pos.y<coords.y||pos.y>=coords.y+coords.height)room1=sub_000000014029DA80(room,pos.x,pos.y);
 if(room1){for(int x=i;x<j;x+=2){GetCoords_14036AF70(room1,&coords);pos.x=x+center.x;auto room2=room1;
 // Retail still tests pos.y here; preserve the source bug explicitly documented in D2MOO.
 if(pos.x<coords.x||pos.y>=coords.x+coords.width)room2=sub_000000014029DA80(room1,pos.x,pos.y);
 if(room2&&!Check_14036AF70(room2,pos.x,pos.y,2*size+1,mask)&&(unsigned)pos.x>=(unsigned)coords.x&&(unsigned)pos.x<(unsigned)(coords.x+coords.width)&&(unsigned)pos.y>=(unsigned)coords.y&&(unsigned)pos.y<(unsigned)(coords.y+coords.height)){
 point->x=(size>>1)+pos.x;point->y=(size>>1)+pos.y;*out=sub_000000014029DA80(room2,point->x,point->y);return;}}}}
 ++j;}*out=nullptr;
}
