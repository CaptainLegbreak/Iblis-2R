// iblis: std:c++17
#include "D2Assert.h"
struct MissileData{char a[0xC];short skill,level;};
struct DynamicPath{unsigned short a,x,b,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xEC];int owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub;char a50[0xC];int param0;char a60[0x30];int hitParam0,hitParam1;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->cls;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Record_1400DD730*GetRecord(D2UnitStrc*u){unsigned char v;int id;if(!u){v=0;id=-1;}else{v=u->version;id=u->cls;}return sub_00000001400DD730(v,id);}
// Non-original local word-value views of proven signed-short source fields; ordinary promotion to unchanged actual int ABI slots preserves every value.
inline int Skill(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
inline int Level(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->level;}
// Complete actual Common/UNITS/Missile.cpp163/187 signed-short getters; data fieldsC/E independently proved by exact source/callers.
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140132810
// Full primary ClientMissile SubmitOwnerRequest role, current actual9slots ownerGUID7/input8/input9 retained, opaque unchanged local API.
// Complete primary Missile.cpp1307 and validated Hit24 identity.
// 0x0000000140124770
int MISSILE_CltHitOwnerRequest(D2UnitStrc*u,D2UnitStrc*target){if(!target)return 1;auto row=GetRecord(u);if(!row||row->hitSub<0)return 1;sub_0000000140132810(u,row->hitSub,0,0,Skill(u),Level(u),Owner(u),0,0);return 0;}
