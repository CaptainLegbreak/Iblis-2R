// Full primary PATH_ComputePathChargedBolt PathMisc879; positively identified by complete source-known MissileToTarget dispatcher pathType10 call, receives actual Unit.seed+28.
struct D2PathPointStrc{unsigned short X,Y;};
struct Path{unsigned short fracX,x,fracY,y;char gap8[8];D2PathPointStrc target;char gap14[0x20];int count;char gap38[0x85];unsigned char distance;char gapBE[10];D2PathPointStrc points[78];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Directions{int first,second,third;};
extern const Coord g_000000014156F7B0[8]; // 0x000000014156F7B0
extern const Directions g_000000014156FA70[25]; // 0x000000014156FA70
int sub_000000014028BAC0(D2PathPointStrc,D2PathPointStrc); // 0x000000014028BAC0
// Full PathMisc872 local inline RNG returns low32 (unlike global full64 Seed API); high/low state updates retained.
inline unsigned Roll(Seed*s){unsigned __int64 value=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return(unsigned)value;}
// Full PathUtil239 GetDirections, retail expanded; unused second/third outputs naturally optimized away.
inline void GetDirections(int*out,D2PathPointStrc a,D2PathPointStrc b){int i=sub_000000014028BAC0(a,b);out[0]=g_000000014156FA70[i].first;out[1]=g_000000014156FA70[i].second;out[2]=g_000000014156FA70[i].third;}
// 0x0000000140260F70
int sub_0000000140260F70(Path*path,Seed*seed){

 int maxPoints=path->distance;int index=0;D2PathPointStrc previous;previous.X=path->x;previous.Y=path->y;
 // Non-original placement of the immutable offset-table initialization after coordinate snapshots, preserving all actual data and accesses.
 int offsets[32]={-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,0,1,-1,1};
 int directions[3];GetDirections(directions,previous,path->target);maxPoints>>=1;
 for(;index<maxPoints;++index){unsigned dir=offsets[Roll(seed)&31];dir=(directions[0]+dir)%8;path->points[index]=previous;previous.X+=2*g_000000014156F7B0[dir].x;previous.Y+=2*g_000000014156F7B0[dir].y;}
 path->points[index]=previous;++index;path->count=index;return index;
}
