// Complete primary Outdoors195 SpawnPresetFarAway. Retain ALL SEVEN original source formals. Whole modern target reads only firstfour and fixes picked=-1,offset=1,flags=15 locally; lastthree original formals are unused, never invented for codegen.
using U64=unsigned long long;using U32=unsigned;
struct Seed{U32 low,high;};
struct Coord{int x,y,width,height;};
struct Outdoor{char p[0xB0];int gridWidth,gridHeight;};
struct Level{char p[0x18];Outdoor*out;char q[4];Coord coord;char r[0x1B0];Seed seed;};
bool sub_00000001402F3A00(unsigned char,Level*,int,int,int,int,int); // 0x00000001402F3A00
// iblis: differs this caller sets up all seven arguments; the other unit only takes the address
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs full primary/current whole call prove seven physical inputs including dataset/Level,x,y,preset,picked,bool. Older address-only callback declaration had three, all used inputs retained here.
extern "C" int abs(int);
#pragma intrinsic(abs)
__forceinline U32 Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
__forceinline U32 Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
// The search itself. The last three arguments every caller of this kind passes are not needed here.
__forceinline int PlaceNearest(unsigned char version, Level* level, Coord* coords, int preset, int /*nPickedFile*/, int /*nOffset*/, int /*nFlags*/){
 Outdoor*out=level->out;
 const int posX=level->coord.x;const int posY=level->coord.y;
 const int width=out->gridWidth-2;const int height=out->gridHeight-2;
 const int offsetX=Limited(&level->seed,width);const int offsetY=Limited(&level->seed,height);
 int bestDistance=0;const int centerX=coords->width/2+coords->x;const int centerY=coords->height/2+coords->y;
 int bestX=-1;int bestY=-1;
 for(int j=0;j<=height;++j){for(int i=0;i<=width;++i){
 const int y=(j+offsetY)%height+1;const int x=(i+offsetX)%width+1;
 if(sub_00000001402F3A00(version,level,x,y,preset,1,15)){
 const int dx=abs(8*x-centerX+posX+4);const int dy=abs(8*y-centerY+posY+4);
 const int distance=(dx>dy?dy+2*dx:dx+2*dy)/2;
 if(bestDistance<distance){bestDistance=distance;bestX=x;bestY=y;}
 }
 }}
 if(bestX!=-1&&bestY!=-1){sub_00000001402F3BA0(version,level,bestX,bestY,preset,-1,false);return 1;}
 return 0;
}

// 0x00000001402F3F10
int sub_00000001402F3F10(unsigned char version, Level* level, Coord* coords, int preset, int nPickedFile, int nOffset, int nFlags){
 return PlaceNearest(version, level, coords, preset, nPickedFile, nOffset, nFlags);
}
