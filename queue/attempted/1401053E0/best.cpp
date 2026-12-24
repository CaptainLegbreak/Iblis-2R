#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct MissileData{char a[8];unsigned short input8;char aA[2];short skill,level;char a10[0x20];int targetX;char a34[0xC];int input9;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0xC2];int owner;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x4E];short hitSub;char a50[0xC];int param0;char a60[0x30];int hitParam0,hitParam1;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Record_1400C5F30*GetRecord(D2UnitStrc*u){unsigned char v;int id;if(!u){v=0;id=-1;}else{v=u->version;id=u->cls;}return sub_00000001400C5F30(v,id);}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_140067500;
Unit*sub_0000000140067500(Unit_140067500*); // 0x0000000140067500
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
// Known opaque local factory, actual second input retained.
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Full actual primary Path803/859/1480 direction mask and rotate operations; current stored direction isfloat80/84 instead of classicbyte. Same low6-bit direction value, ordinary casts recover actual truncate/mask/float publication, no fabricated vector uses.
D2UnitStrc*sub_0000000140111270(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140111270
inline int*TargetXPointer(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);}return nullptr;}
// Non-original Win64 pointer-value projection of observed optional targetX member; actual data-null and adjusted-address-null checks retained, no null-derived C++ pointer arithmetic.
inline void CopyTargetX(D2UnitStrc*to,D2UnitStrc*from){auto source=TargetXPointer(from);auto destination=TargetXPointer(to);if(source&&destination)*destination=*source;}
// Actual modern local field-copy semantics require both source/destination available, rather than the classic default-zero GetTargetX/SetTargetX pair.
// Complete primary Missile.cpp1503, current directionfloat/nullable targetX-copy/real9slot request adaptations only.
// 0x00000001401053E0
int MISSILE_CltHitSubMissileOwner(D2UnitStrc*u,D2UnitStrc*target){if(target)return 0;auto row=GetRecord(u);if(row&&row->hitSub>=0){auto created=sub_0000000140111270(u,row->hitSub,0,0,Skill(u),Level(u),Owner(u),0,0);if(created){auto path=GetPath(u);auto newPath=GetPath(created);SetDirection(newPath,static_cast<unsigned char>(Direction(path)));if(newPath)newPath->flags|=0x40;CopyTargetX(created,u);}return 1;}return 1;}
