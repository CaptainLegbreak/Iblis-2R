extern "C" int abs(int);
#pragma intrinsic(abs)
// PATH_Straight_Compute, primary PathMisc.cpp511, source-anchored PathFunction ordinal7.
struct Point{unsigned short x,y;};
struct Path{char gap[0x30];int index,count;char gap38[0x90];Point points[78];}; // Source D2Path.h119 actual78 capacity, widened pointer layout.
struct Info{Point start,target;char gap8[0x14];unsigned char distance;char gap1D[0x1B];Path*path;};
int sub_00000001402A7610(Info*); // 0x00000001402A7610
// iblis: differs older ignored-return partial declaration: complete PATH_Toward source andCalcPath table/call prove actualint return andInfo view.
int sub_00000001402FC770(Info*); // 0x00000001402FC770
extern const int g_000000014172D330[64]; // 0x000000014172D330
// Full PathMisc105 heuristic body, retail inlined. Non-original standard abs intrinsic spells the same bounded unsigned16-coordinate absolute differences; literal negative-branch source compiled302 instead of270.
__forceinline int Heuristic(Point a,Point b){int dx=abs(a.x-b.x);int dy=abs(a.y-b.y);if(dx<8&&dy<8){int n=g_000000014172D330[dx+8*dy];if(n<0)return 0;return n+1;}if(dx>dy)return dy+2*dx;return dx+2*dy;}
// 0x00000001402A8950
int sub_00000001402A8950(Info*info){
 Path*path=info->path;path->index=0;path->count=0;
 int points=sub_00000001402A7610(info);
 if(points){Point last=path->points[points-1];if(Heuristic(last,info->target)<=info->distance&&(last.x!=info->start.x||last.y!=info->start.y))return points;}
 int dx=info->start.x-info->target.x;const int diffX=dx<0?-dx:dx;
 int dy=info->start.y-info->target.y;const int diffY=dy<0?-dy:dy;
 const int squared=diffX*diffX+diffY*diffY;
 if(squared<=18*18){if(int astar=sub_00000001402FC770(info))return astar;else if(points)points=sub_00000001402A7610(info);}
 return points;
}


