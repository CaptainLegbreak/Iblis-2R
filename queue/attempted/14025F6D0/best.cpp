// Complete primary PATH_ComputeOffsetPath, PathMisc.cpp308; known ordinary PathFunction dispatch path, independently controlled by matched BackupTurn.
struct D2PathPointStrc{unsigned short X,Y;};
struct Path{char gap[0x34];int count;char gap38[0x8C];int direction;D2PathPointStrc points[78];};
struct Info{D2PathPointStrc start,target;char gap8[0x18];int maxDistance;char gap24[0x14];Path*path;};
struct Coord{int x,y;};
// Non-original named triplet view of the three direction candidates; no indexed buffer arithmetic.
struct Triplet{int first,second,third;};
extern const Coord g_000000014156F7B0[8]; // 0x000000014156F7B0
extern const int g_000000014156FA70[25][3]; // 0x000000014156FA70
int sub_000000014028BAC0(D2PathPointStrc,D2PathPointStrc); // 0x000000014028BAC0
// Modern actual caller puts Info first, packed point second, candidate directions third, selected direction fourth. Source PATH_FindFreeDirection remains opaque ordinary collision search.
int sub_000000014025F480(Info*,D2PathPointStrc,Triplet*,int*); // 0x000000014025F480
// Full PathUtil239 PATH_GetDirections is LTCG-expanded here; triplets table supplied by matched direction index.
inline void GetDirections(Triplet& directions,D2PathPointStrc start,D2PathPointStrc target){int n=sub_000000014028BAC0(start,target);directions.first=g_000000014156FA70[n][0];directions.second=g_000000014156FA70[n][1];directions.third=g_000000014156FA70[n][2];}
// 0x000000014025F6D0
int sub_000000014025F6D0(Info*info){
 Path*path=info->path;int previous=0xFF;int count=path->count;const int maxDistance=info->maxDistance;
 D2PathPointStrc last=info->start;const int offset=path->direction;
 int added=0;const D2PathPointStrc target=info->target;D2PathPointStrc current=last;int distance;
 for(distance=0;distance<maxDistance;++distance){
  if(current.X==target.X&&current.Y==target.Y)break;
  added=0;Triplet directions;GetDirections(directions,last,target);
  directions.first=(directions.first+offset)&7;directions.second=(directions.second+offset)&7;directions.third=(directions.third+offset)&7;
  int direction;if(!sub_000000014025F480(info,last,&directions,&direction)||((direction-4)&7)==previous)break;
  current.X+=g_000000014156F7B0[direction].x;current.Y+=g_000000014156F7B0[direction].y;
  if(direction!=previous){path->points[count]=last;++count;added=1;}
  last=current;previous=direction;
 }
 if(!added&&distance!=0){path->points[count]=last;++count;}
 path->count=count;return count;
}
