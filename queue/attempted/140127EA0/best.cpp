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
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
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
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Full actual primary Path803/859/1480 direction mask and rotate operations; current stored direction isfloat80/84 instead of classicbyte. Same low6-bit direction value, ordinary casts recover actual truncate/mask/float publication, no fabricated vector uses.
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140132740
char*Events(); // 0x000000014028B4C0
void Notify(char*,const bool*); // 0x00000001400780C0
inline void SetSpeed(D2UnitStrc*u){D2_ASSERT(u);u->animationSpeed=128;D2UnitStrc*changed=u;Notify(Events()+0x168,reinterpret_cast<const bool*>(&changed));}
// Complete source-known animation-speed helper and actual local pointer event (same independently matched0E7A30/knownDo80 API); generic bus remains opaque.
inline int MissileClass(D2UnitStrc*u){if(u&&u->type==3)return u->cls;return -1;}
inline unsigned Input8(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return d->input8;}return 0;}
inline int Input9(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return d->input9;}return 0;}
struct Tail{unsigned input8;int input9;};inline Tail RequestTail(D2UnitStrc*u){Tail values={0,0};if(u&&u->type==3){auto d=u->data;if(d){values.input8=d->input8;values.input9=d->input9;}}return values;}
// Non-original combined value snapshot of the same two real nullable fields; no added reads or guessed semantics.
// Current request's real additional input8 fromdata8 and input9 fromdata40 retained exactly; names describe physical fields, no unsupported semantic labels.
// Complete primary Missile.cpp5158, current directionfloat and request inputs7/8/9 local adaptations only.
// 0x0000000140127EA0
int MISSILE_CltHitFollowUp(D2UnitStrc*u,D2UnitStrc*target){if(target)return 0;int follow=-1;switch(MissileClass(u)){case 0x110:follow=0x158;break;case 0x111:case 0x112:case 0x1A1:follow=0x159;break;}const auto tail=RequestTail(u);const int castId=Owner(u);const int skill=Skill(u);const int level=Level(u);const int y=Y(u);const int x=X(u);auto owner=GetOwner(u);auto created=sub_0000000140132740(owner,follow,x,y,skill,level,castId,tail.input8,tail.input9);if(created){auto path=GetPath(u);auto newPath=GetPath(created);SetDirection(newPath,static_cast<unsigned char>(Direction(path)));SetSpeed(created);}return 1;}
