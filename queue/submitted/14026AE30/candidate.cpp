#include "D2Assert.h"
// Full primary PATH_MissileToTarget Path.cpp1650, positive full CalcPath pathflag40000 branch; full BlessedHammer PathMisc620 is LTCG-inlined.
struct Point{unsigned short x,y;};// Exact primary D2Path.h D2FP32_16 union forms; packed Path declaration follows that source header.
union FixedPoint{struct{unsigned x,y;};struct{unsigned short fracX,posX,fracY,posY;};};

#pragma pack(push,1)
struct Path{FixedPoint position;char gap8[0x2C];int count;char gap38[0x10];unsigned flags;char gap4C[4];int type;char gap54[0x74];Point points[78];};
#pragma pack(pop)
struct Seed{unsigned low,high;};struct Unit{char gap[0x28];Seed seed;};
int sub_000000014026A380(Path*); // 0x000000014026A380
int sub_00000001402A8CE0(Path*,Seed*); // 0x00000001402A8CE0
extern float g_00000001419A22C0[512]; // 0x00000001419A22C0
// Complete ordinary LUT math helpers Fog/Src/ErrorManager.cpp2553/2559, retail inlined; no reporter/protection implementation.
inline float Cos(int angle){return g_00000001419A22C0[(angle+128)&511];}
inline float Sin(int angle){return g_00000001419A22C0[angle&511];}
// Current real seed-address access checks incoming unit; these are the two observed retail assert sites.
inline Seed*SeedOf(Unit*u){D2_ASSERT(u);return &u->seed;}
__forceinline int Hammer(Path*path,Seed*seed){
 FixedPoint center=path->position;FixedPoint previous=center;int angle=0;int radius=0;int count=0;
 do{radius+=0x2580;angle+=16;float fRadius=float(radius);
 // Current signed hardware conversion is widened to unsigned position addition; bounded displacement is a signed spatial delta, unlike classic unsigned direct-cast spelling.
 unsigned x=(int)(Cos(angle)*fRadius)+center.x;
 unsigned y=(int)(Sin(angle)*fRadius)+center.y;
 if((unsigned short)(x>>16)!=(unsigned short)(previous.x>>16)||(unsigned short)(y>>16)!=(unsigned short)(previous.y>>16)){
  previous.x=x;const unsigned newY=y;previous.y=newY;path->points[count].x=(unsigned short)(x>>16);path->points[count].y=(unsigned short)(newY>>16);++count;
 }
 }while(count<77);path->count=count;return count;
}
// 0x000000014026AE30
int sub_000000014026AE30(Path*path,Unit*unit){switch(path->type){
 case 4:if(sub_000000014026A380(path)){path->flags|=0x20;return path->count;}path->flags&=~0x20;return 0;
 case 10:sub_00000001402A8CE0(path,SeedOf(unit));path->flags|=0x20;return path->count;
 case 14:Hammer(path,SeedOf(unit));path->flags|=0x20;return path->count;
 default:D2_ASSERT(false);
 }return 0;
}
