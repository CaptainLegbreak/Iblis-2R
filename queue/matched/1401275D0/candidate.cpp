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
inline int Skill(D2UnitStrc*u){if(!u||u->type!=3)return 0;MissileData*d=u->data;if(!d)return 0;return d->skill;}
inline int Level(D2UnitStrc*u){if(!u||u->type!=3)return 0;MissileData*d=u->data;if(!d)return 0;return d->level;}
// Complete actual Common/UNITS/Missile.cpp163/187 signed-short getters; data fieldsC/E independently proved by exact source/callers.
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
int MISSILE_SpawnBurst(D2UnitStrc*,int,int,int,int,int,int,int); // 0x0000000140122B40
// Complete primary Missile.cpp1223 source role, actual current eight-slot API inserts ownerGUID6 before original perStep7/mult8. All actual inputs retained, opaque local missile creation.
// Complete primary Missile.cpp3964, validated Hit57 identity.
// 0x00000001401275D0
int MISSILE_CltHitBurstNoUnit(D2UnitStrc*u,D2UnitStrc*target){auto row=GetRecord(u);if(!row||row->hitSub<0)return 1;if(target)return 0;MISSILE_SpawnBurst(u,row->hitParam0,row->hitSub,Skill(u),Level(u),Owner(u),row->hitParam1,1);return 1;}
