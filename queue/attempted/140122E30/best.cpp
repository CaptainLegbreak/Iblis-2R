#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned low,high;};
struct MissileData{char a[0xC];short skill,level;char gap10[0x20];int targetX,targetY;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc{int type,classId;char a8[8];MissileData*data;char a18[0x10];Seed_0000000140116E40 seed;char a30[0x48];Gfx*gfx;char a80[0xAC];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short first,last,third;char gap54[0x3C];int param;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
// Complete primary SubmitOwnerRequest role; modern extra plus two zero slots retained. Opaque ordinary client missile API, no body/clobber claim.
void sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int ClassId(D2UnitStrc*u){if(u)return u->classId;return -1;}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline Record_1400DD730* Record(D2UnitStrc*u){if(!u)return sub_00000001400DD730(0,-1);return sub_00000001400DD730(u->version,u->classId);}
extern "C" void* memset(void*,int,unsigned long long);
struct Unit_14006EC60;
struct Unit;
Unit* sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
extern int g_ringX[8]; // 0x14171C7B8
extern int g_ringY[8]; // 0x14171C8B0
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int* TargetXValue(D2UnitStrc*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int* TargetYValue(D2UnitStrc*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(D2UnitStrc*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(D2UnitStrc*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
// Full primary Client/UNIT/Missile.cpp2066. Modern native widens positive step/index to64 bits; avoids int induction overflow while preserving observed <=8 visits.
// 0x140122E30
int sub_0000000140122E30(D2UnitStrc*u,D2UnitStrc*unusedHit){auto owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner)return 1;auto row=sub_00000001400DD730(Version(u),ClassId(u));if(!row||row->first<0)return 1;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=2;p.owner=owner;p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);int n=row->param;if(n<1)n=1;for(long long i=0;i<8;i+=n){p.targetX=g_ringX[i];p.targetY=g_ringY[i];auto made=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(made){TargetX(made,g_ringX[i]);TargetY(made,g_ringY[i]);}}return 1;}
