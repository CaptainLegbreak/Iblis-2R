#include <cstdlib>
struct Room_140263330;struct Path{unsigned short x,y,targetX,targetY;Room_140263330*room;char pad10[0x20];int mode,mask;};extern const int g_000000014163C320[]; // 0x000000014163C320
int sub_0000000140264150(Room_140263330*,int,int,int,int); // 0x0000000140264150
// 0x0000000140223650
void sub_0000000140223650(Path*path){int x=path->targetX,y=path->targetY;int dx=std::abs(x-path->x),dy=std::abs(y-path->y);if(dx>=5||dy>=5||(!dx&&!dy))return;long long ix=static_cast<long long>(x)-path->x+4,iy=static_cast<long long>(y)-path->y+4;int mode=path->mode,mask=path->mask;int stepX=g_000000014163C320[iy*9+ix],stepY=g_000000014163C320[ix*9+iy];int n=dx>dy?dx:dy;for(;n<5;++n){x+=stepX;y+=stepY;if(sub_0000000140264150(path->room,x,y,mode,mask))break;path->targetX=static_cast<unsigned short>(x);path->targetY=static_cast<unsigned short>(y);}}
