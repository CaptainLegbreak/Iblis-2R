#include <cstdlib>
struct Room_1402AB0A0;struct Path{unsigned short x,y,targetX,targetY;Room_1402AB0A0*room;char pad10[0x20];int mode,mask;};extern const int g_0000000141728650[]; // 0x0000000141728650
int sub_00000001402ABEC0(Room_1402AB0A0*,int,int,int,int); // 0x00000001402ABEC0
// 0x000000014026A4D0
void sub_000000014026A4D0(Path*path){int x=path->targetX,y=path->targetY;int dx=std::abs(x-path->x),dy=std::abs(y-path->y);if(dx>=5||dy>=5||(!dx&&!dy))return;long long ix=static_cast<long long>(x)-path->x+4,iy=static_cast<long long>(y)-path->y+4;int mode=path->mode,mask=path->mask;int stepX=g_0000000141728650[iy*9+ix],stepY=g_0000000141728650[ix*9+iy];int n=dx>dy?dx:dy;for(;n<5;++n){x+=stepX;y+=stepY;if(sub_00000001402ABEC0(path->room,x,y,mode,mask))break;path->targetX=static_cast<unsigned short>(x);path->targetY=static_cast<unsigned short>(y);}}
