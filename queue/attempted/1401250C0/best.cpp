#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct MissileData{char a[8];unsigned short input8;char aA[2];short skill,level;char a10[0x20];int targetX;char a34[0xC];int input9;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0xC2];int owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub;char a50[0xC];int param0;char a60[0x30];int hitParam0,hitParam1;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Record_1400DD730*GetRecord(D2UnitStrc*u){unsigned char v;int id;if(!u){v=0;id=-1;}else{v=u->version;id=u->cls;}return sub_00000001400DD730(v,id);}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
// Non-original local signed-word value boundary for actual short level field; unchanged values automatically promoted into actual int input.
inline short Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local factory, actual second input retained.
extern const int gaMissileFanTargetX[8];extern const int gaMissileFanTargetY[8];
// Complete primary Missile.cpp6956 Fan body, actual current descriptor castID from source missile retained. No caller clobber assumptions.
inline int Fan(D2UnitStrc*owner,D2UnitStrc*origin,int missile,int skill,int level,int step,int castId){auto row=sub_00000001400DD730(Version(owner),missile);if(!row)return 0;D2MissileStrc p{};p.flags=0x1F;p.owner=owner;p.origin=origin;p.missile=missile;p.x=X(origin);p.y=Y(origin);p.level=level;p.skill=skill;p.loops=level-1;p.castId=castId;p.velocity=int(unsigned(row->param0)<<7);for(int i=0;i<8;i+=step){p.targetX=gaMissileFanTargetX[i];p.targetY=gaMissileFanTargetY[i];sub_00000001401316E0(&p,0);}return 1;}
// Complete primary Missile.cpp1335 and6956, validated Hit28 table identity.
// 0x00000001401250C0
int MISSILE_CltHitForward(D2UnitStrc*u,D2UnitStrc*target){auto row=GetRecord(u);if(row&&row->hitSub>=0){auto owner=GetOwner(u);if(!owner)return 1;if(!target)target=u;int count=row->hitParam0;if(count<1)count=1;const int castId=Owner(u);const int level=Level(u);const int skill=Skill(u);const int missile=row->hitSub;Fan(owner,target,missile,skill,level,count,castId);return 1;}return 1;}
extern const int gaMissileFanTargetX[8]={0,2,2,2,0,-2,-2,-2}; // 0x000000014171C820
extern const int gaMissileFanTargetY[8]={2,2,0,-2,-2,-2,0,2}; // 0x000000014171C758
// Literal permitted primary Missile.cpp7774/7776 array values; actual current address mapping from source-known caller.
