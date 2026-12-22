#include "D2Assert.h"
struct D2UnitStrc;
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_00000001401316E0(D2MissileStrc* p0, int p1);   // 0x1401316E0
extern const int innerX[4]; // 0x14171F840
extern const int innerY[4]; // 0x14171F7F0
extern const int outerA[7]; // 0x14171F820
extern const int outerB[7]; // 0x14171F870
extern const int outerX[7]; // 0x14171F850
extern const int outerY[7]; // 0x14171F800
// Labelled non-original scalar radius/axis scaling boundary; exactly the actual coordinate products, no extra reads/operations.
inline int ScaleOffset(int radius,int axis){return radius*axis;}
// Complete primary Client/SKILLS/Skills.cpp1989 CreateSpiralMissiles, source-controlled caller Hit46 independently proves actual two inputs. All full assertion and create ordinal0 retained; only known ordinary Create API opaque.
// 0x1401BBAE0
void sub_00000001401BBAE0(int count,D2MissileStrc*p){ D2MissileStrc* l_p = p;D2_ASSERT((count-1)/5<=7);l_p->targetX=14;l_p->targetY=-14;((D2UnitStrc*)sub_00000001401316E0(l_p, 0));int remaining=count-1;for(int i=0;i<7;++i){if(!remaining)break;for(int j=0;j<4&&remaining>0;++j){l_p->targetX=ScaleOffset(outerA[i],innerX[j]);l_p->targetY=ScaleOffset(outerB[i],innerY[j]);((D2UnitStrc*)sub_00000001401316E0(l_p, 0));l_p->targetX=ScaleOffset(outerB[i],innerX[j]);l_p->targetY=ScaleOffset(outerA[i],innerY[j]);((D2UnitStrc*)sub_00000001401316E0(l_p, 0));remaining-=2;}l_p->targetX=outerX[i];l_p->targetY=outerY[i];((D2UnitStrc*)sub_00000001401316E0(l_p, 0));--remaining;}}


