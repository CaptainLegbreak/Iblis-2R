#include "D2Assert.h"
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char unknown0[0x10];int x,y;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xEC];int owner;char a130[0x8D];unsigned char version;};
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct Record_1401B7560{char a[0x84];int auraRange;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
// iblis: differs same actual Unit prefix view as canonical Unit.
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
// Canonical legacy Room label preserved; independent exact callers prove returned actual Unit prefix, same pointer projection.
inline D2UnitStrc*Target(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same actual Unit prefix view as known target-coordinate helper.
void SKILLDESC_MissileScatter(D2UnitStrc*,int,int,int,int,int,int,int); // 0x0000000140201C80
// Primary SkillDesc.cpp4056 local seed/random scatter helper, all eight inputs opaque unchanged.
// Full primary SkillDesc.cpp4090, no caller-side primitive replacement.
// 0x0000000140201E60
int SKILLDESC_CltDoMissileScatterAtTarget(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;int count=sub_0000000140200F70(u,id,level);if(count<=0)count=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->auraRange,id,level);int x,y;auto target=Target(u);if(target){x=X(target);y=Y(target);}else if(!sub_00000001401B7730(u,&x,&y))return 0;SKILLDESC_MissileScatter(u,x,missile,x,y,count,id,level);return 1;}
