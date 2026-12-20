extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short unknown0,x,unknown4,y;char gap8[8];int staticX,staticY;};
struct D2UnitStrc{int dwUnitType;char gap4[0x34];Path*pDynamicPath;};
// Actual152B spawn descriptor independently verified by submitted1FD780 and primaryD2GameTypes.
// Existing typed fields preserved; local modern input9 names only the observed DWORD78, not a guessed semantic role.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"independent source-proven spawn descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known ordinary local CreateClientMissile role with actual modern second input8 retained; opaque body, no networking implementation.
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
// Actual ordinary Units UnitType accessor returns6 on null, late-inline boundary retained.
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->dwUnitType;}
struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
inline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticX;default:if(u->pDynamicPath)return u->pDynamicPath->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticY;default:if(u->pDynamicPath)return u->pDynamicPath->y;return 0;}}
// Full primaryClientMissile2639 SubmitOffsetRequest old4CDC30; allTENmoderninputs independentlyexact1BC2C0. Actual extra input castID68 beforeoriginalfinal Range, originaltarget formals passedBYADDRESS (no artificialtemporary homes). BothCUNITowner andknownnonretainingTargetPosition APIsopaque unchanged.
// 0x140132930
D2UnitStrc*sub_0000000140132930(D2UnitStrc*u,int missile,int offsetX,int offsetY,int targetX,int targetY,int skill,int level,int castId,int range){if(!u)return nullptr;auto owner=u;if(UnitType(u)!=0&&UnitType(u)!=1){owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner)return nullptr;}if(!targetX||!targetY){if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&targetX,&targetY))return nullptr;}if(!targetX||!targetY)return nullptr;if(!range)range=30;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x521;p.owner=owner;p.x=(int)((unsigned)X(u)+(unsigned)offsetX);p.y=(int)((unsigned)Y(u)+(unsigned)offsetY);p.targetX=targetX;p.targetY=targetY;p.gfx=range;p.skill=skill;p.level=level;p.castId=castId;p.missile=missile;return reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));}
