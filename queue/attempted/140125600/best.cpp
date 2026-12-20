#include "D2Assert.h"
struct D2UnitStrc;
struct Data{char gap[0xC];short skill,level;char gap10[0x20];int targetX,targetY;};
struct Seed{unsigned low,high;};
struct Unit{int type,cls,id,mode;Data*data;char gap18[0x10];Seed seed;char gap30[0xF4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x4E];short sub[3];char gap54[0x3C];int hitParams[3];};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// iblis: differs same actual460B Missile record, full source hitSub4E/50/52 andhitParams90/94 projection.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
// Labelled unsigned32 class-value view preserves actual field bits and all-ones null sentinel at canonical signed boundary.
inline unsigned Class(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->cls);}
inline int Skill(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
// Labelled same-value initialized result boundary for the actual nullable signed-short field getter.
inline int Level(Unit*u){int value=0;if(u&&u->type==3&&u->data)value=u->data->level;return value;}
inline unsigned Extra(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->castId);}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
Unit*sub_000000014006EC60(Unit*); // 0x14006EC60
extern int g_ringX[64]; // 0x14171C2D0
extern int g_ringY[64]; // 0x14171C600
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline int*TX(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TY(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int value){auto p=TX(u);if(p)*p=value;}
inline void TargetY(Unit*u,int value){auto p=TY(u);if(p)*p=value;}
// Full primary Missile.cpp1365 and1412 duplicate source table4/30, currentconstant data/code folded toONEVA; oneactualdefinition, no rework.
// 0x140125600
int sub_0000000140125600(Unit*u,Unit*unused){auto r=sub_00000001400DD730(Version(u),static_cast<int>(Class(u)));if(!r||r->sub[0]<0)return 1;auto owner=sub_000000014006EC60(u);if(!owner)return 1;D2MissileStrc p={};p.flags=2;p.owner=reinterpret_cast<D2UnitStrc*>(owner);p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=Skill(u);p.level=Level(u);p.castId=static_cast<int>(Extra(u));p.missile=r->sub[0];int step=r->hitParams[0];if(step<1)step=1;for(int i=0;i<64;i+=step){p.targetX=g_ringX[i];p.targetY=g_ringY[i];auto made=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(made){TargetX(made,g_ringX[i]);TargetY(made,g_ringY[i]);}}return 1;}
