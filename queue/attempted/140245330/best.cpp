#include <cstdlib>
struct Point {int x,y;};
struct SmallPoint {unsigned short x,y;};
#pragma pack(push,1)
struct Path {Point current;char pad8[0x28];int index;char pad34[0x1c];int mode;char pad54[0x42];Point offset;char pad9e[0x2a];SmallPoint points[1];};
#pragma pack(pop)
// 0x0000000140245330
int sub_0000000140245330(Path* path,Point* output){auto offset=path->offset;*output=offset;if(path->mode==4)return 0;auto point=path->points[path->index];int x=static_cast<int>((unsigned(point.x)<<16)+0x8000u-static_cast<unsigned>(path->current.x));int y=static_cast<int>((unsigned(point.y)<<16)+0x8000u-static_cast<unsigned>(path->current.y));int dominant=std::abs(offset.x)>std::abs(offset.y)?offset.x:offset.y;if(std::abs(x)>std::abs(dominant)||std::abs(y)>std::abs(dominant))return 0;output->x=x;output->y=y;return 1;}
