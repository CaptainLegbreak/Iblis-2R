extern "C" int abs(int);
#pragma intrinsic(abs)
// PATH_Straight_Compute, primary PathMisc.cpp511, source-anchored PathFunction ordinal7.
struct Point{unsigned short x,y;};
struct Path{char gap[0x30];int index,count;char gap38[0x90];Point points[78];}; // Source D2Path.h119 actual78 capacity, widened pointer layout.
struct Info{Point start,target;char gap8[0x14];unsigned char distance;char gap1D[0x1B];Path*path;};
int sub_000000014025F8A0(Info*); // 0x000000014025F8A0
// iblis: differs older ignored-return partial declaration: complete PATH_Toward source andCalcPath table/call prove actualint return andInfo view.
int sub_00000001402B4940(Info*); // 0x00000001402B4940
extern const int g_0000000141640E90[64]; // 0x0000000141640E90
// Full PathMisc105 heuristic body, retail inlined. Non-original standard abs intrinsic spells the same bounded unsigned16-coordinate absolute differences; literal negative-branch source compiled302 instead of270.
__forceinline int Heuristic(Point a,Point b){int dx=abs(a.x-b.x);int dy=abs(a.y-b.y);if(dx<8&&dy<8){int n=g_0000000141640E90[dx+8*dy];if(n<0)return 0;return n+1;}if(dx>dy)return dy+2*dx;return dx+2*dy;}
// 0x0000000140260BE0
int sub_0000000140260BE0(Info*info){
 Path*path=info->path;path->index=0;path->count=0;
 int points=sub_000000014025F8A0(info);
 if(points){Point last=path->points[points-1];if(Heuristic(last,info->target)<=info->distance&&(last.x!=info->start.x||last.y!=info->start.y))return points;}
 int dx=info->start.x-info->target.x;const int diffX=dx<0?-dx:dx;
 int dy=info->start.y-info->target.y;const int diffY=dy<0?-dy:dy;
 const int squared=diffX*diffX+diffY*diffY;
 if(squared<=18*18){if(int astar=sub_00000001402B4940(info))return astar;else if(points)points=sub_000000014025F8A0(info);}
 return points;
}


