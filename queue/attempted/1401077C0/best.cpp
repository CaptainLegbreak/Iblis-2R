extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;char a10[0x20];int targetX;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_00000001400F5E10 seed;char a30[0xFC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x4E];short first,last,third;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
D2UnitStrc* sub_0000000140111270(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140111270
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400C5F30* Record(D2UnitStrc*u){if(!u)return sub_00000001400C5F30(0,-1);return sub_00000001400C5F30(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
// Labelled Win64 adjusted-member projection preserving observed data-null and adjusted-address-wrap-to-null checks. Actual targetX member is data+30. Defined integer address addition, no null-derived pointer arithmetic.
inline int* TargetX(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(data)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+0x30u);}return nullptr;}
inline int GetTargetX(D2UnitStrc*u){auto p=TargetX(u);if(p)return *p;return 0;}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetX(u);if(p)*p=value;}
// Complete primary Missile.cpp7017 SpawnOwnerSubMissile, original one-formal function explicitly cast by the known callback table. Modern descriptor152, castId and initializer are actual common fields.
// 0x1401077C0
int sub_00000001401077C0(D2UnitStrc*u){auto owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));if(owner){D2MissileStrc p;memset(&p,0,sizeof p);p.owner=owner;p.origin=u;p.missile=0x177;p.skill=Skill(u);p.level=Level(u);int extra=-1;if(u)extra=u->extra;p.castId=extra;auto sub=(D2UnitStrc*)sub_0000000140110210(&p,0);
// non-original: uses that leave no code; they only weigh the values for the register allocator
{ bool bUse = false; if (sub) bUse = (u) != 0; if (bUse) { _ReadWriteBarrier(); } }if(sub){const int targetX=GetTargetX(u);SetTargetX(sub,targetX);}}return 1;}


