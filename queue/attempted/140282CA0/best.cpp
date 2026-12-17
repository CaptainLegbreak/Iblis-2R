#include <cstdlib>
struct D2ActiveRoomStrc;struct Point{int x,y;};
int sub_00000001402AD3C0(D2ActiveRoomStrc*,Point*,Point*,int); // 0x00000001402AD3C0
// 0x0000000140282CA0
int sub_0000000140282CA0(int x,int y,int size,int endX,int endY,int endSize,D2ActiveRoomStrc* room,int mask){int firstRadius=size<3?size:2;int secondRadius=endSize<3?endSize:2;int dx=abs(endX-x),dy=abs(endY-y);if(dx+dy<firstRadius+secondRadius)return 0;if(firstRadius||secondRadius){if(dy<=dx){if(endX>x){x+=firstRadius;endX-=secondRadius;}else{x-=firstRadius;endX+=secondRadius;}}if(dy>=dx){if(endY>y){y+=firstRadius;endY-=secondRadius;}else{y-=firstRadius;endY+=secondRadius;}}}Point start,end;end.x=endX;start.x=x;start.y=y;end.y=endY;return sub_00000001402AD3C0(room,&start,&end,mask);}
