#include "D2Assert.h"
struct D2DynamicPathStrc{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];int staticX,staticY;char gap18[0x30];unsigned flags;char gap4C[0x34];float direction,newDirection;};
struct D2UnitStrc{int dwUnitType;char gap4[0x34];D2DynamicPathStrc*pDynamicPath;char gap40[0xE4];unsigned flags;int unknown128,requestExtra;};
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
int sub_000000014027D8B0(D2UnitStrc*); // 0x14027D8B0
// Full primarySkillsEMon position-inline getters. Unit nonnull precondition inherent in actual first dereference, no added unit assert; guarded actual Path accessors.
inline int PathX(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
inline int PathY(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticX;default:if(u->pDynamicPath)return PathX(u->pDynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticY;default:if(u->pDynamicPath)return PathY(u->pDynamicPath);return 0;}}
inline int Extra(D2UnitStrc*u){if(!u)return -1;return u->requestExtra;}
inline D2DynamicPathStrc*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
inline void SetDirection(D2DynamicPathStrc*p,unsigned char direction){if(p){float value=(float)(unsigned)(direction&63);p->direction=value;p->newDirection=value;}}
inline void SetRotate(D2DynamicPathStrc*p,int rotate){if(p){if(rotate)p->flags&=~0x40u;else p->flags|=0x40u;}}
inline void PathDirection(D2UnitStrc*u,unsigned char direction){auto path=GetPath(u);SetDirection(path,direction);SetRotate(path,0);}
// Full primarySkillsEMon166 CreateMissileRequest old4F0590. Exactmatched1FA1B0 establishesfiveactualinputs andpurpose, conflictingcompiledhintcheat/controller rejected WITHOUTusingunknownbody. Modern Submit9/castID/floatingdirection and actualMarkDead10000 flag preserved. UNITS_GetDirection27D8B0 existingmatchedbody's size label is misleading; fullprimary uses its direction return, API remainsopaqueunchanged.
// 0x1401FA070
int sub_00000001401FA070(D2UnitStrc*u,int missile,int skill,int level,int notify){auto child=sub_0000000140132740(u,missile,X(u),Y(u),skill,level,Extra(u),0,0);if(!child)return 0;PathDirection(child,(unsigned char)sub_000000014027D8B0(u));if(notify)child->flags|=0x10000;return 1;}
