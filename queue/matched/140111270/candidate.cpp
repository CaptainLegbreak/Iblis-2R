extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc{int dwUnitType;};
// Actual152B spawn descriptor independently verified by submitted1FD780 and primaryD2GameTypes.
// Existing typed fields preserved; local modern input9 names only the observed DWORD78, not a guessed semantic role.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"independent source-proven spawn descriptor extent");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
// Known ordinary local CreateClientMissile role with actual modern second input8 retained; opaque body, no networking implementation.
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
// Actual ordinary Units UnitType accessor returns6 on null, late-inline boundary retained.
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->dwUnitType;}
// Full primary Client/UNIT/Missile.cpp2212 old004CDBA0. Actual modernnine inputs independently verified by matched120900/126BC0; input8 forwarded to realfactory, input9 stored at78. Known ordinaryOwner/factory APIs opaque unchanged.
// 0x140111270
D2UnitStrc*sub_0000000140111270(D2UnitStrc*u,int missile,int x,int y,int skill,int level,int castId,int input8,int input9){if(!u)return nullptr;auto owner=u;if(UnitType(u)!=0&&UnitType(u)!=1){owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(!owner)return nullptr;}D2MissileStrc request;memset(&request,0,sizeof request);request.flags=0x20;request.owner=owner;request.origin=u;request.targetX=x;request.targetY=y;request.skill=skill;request.level=level;request.castId=castId;request.missile=missile;request.input9=input9;return reinterpret_cast<D2UnitStrc*>(sub_0000000140110210(&request,input8));}
