#include <cstring>
struct SmallPoint {unsigned short x,y;};
#pragma pack(push,1)
struct Path {unsigned short lowX,x,lowY,y;char pad8[0x28];int index;char pad34[0x5a];int velocityX,velocityY;char pad96[0x222];SmallPoint points[50];unsigned char count;};
#pragma pack(pop)
// 0x0000000140261FD0
bool sub_0000000140261FD0(Path* path){int skipped=0;auto count=path->count;const auto x=path->x,y=path->y;float vx=float(path->velocityX),vy=float(path->velocityY);for(;skipped<count;++skipped){auto point=path->points[skipped];float dot=float(int(point.x)-x)*vx+float(int(point.y)-y)*vy;if(dot>=0.0f||path->index<skipped)break;}if(skipped>0){path->count-=static_cast<unsigned char>(skipped);std::memcpy(path->points,path->points+skipped,path->count*sizeof(SmallPoint));}return skipped!=0;}

