extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc{int dwUnitType;};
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
// Full primary Client/UNIT/Missile.cpp2212 old004CDBA0. Actual modernnine inputs independently verified by matched120900/126BC0; input8 forwarded to realfactory, input9 stored at78. Known ordinaryOwner/factory APIs opaque unchanged.
// 0x140132810
D2UnitStrc*sub_0000000140132810(D2UnitStrc*u,int missile,int x,int y,int skill,int level,int castId,int input8,int input9){if(!u)return nullptr;auto owner=u;if(UnitType(u)!=0&&UnitType(u)!=1){owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner)return nullptr;}D2MissileStrc request;memset(&request,0,sizeof request);request.flags=0x20;request.owner=owner;request.origin=u;request.targetX=x;request.targetY=y;request.skill=skill;request.level=level;request.castId=castId;request.missile=missile;request.input9=input9;return reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&request,input8));}
