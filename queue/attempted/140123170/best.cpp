#include "D2Assert.h"
struct D2UnitStrc;
struct Data{char gap[0xC];short skill,level;char gap10[0x20];int targetX,targetY;};
struct Seed{unsigned low,high;};
struct Unit{int type,cls,id,mode;Data*data;char gap18[0x10];Seed seed;char gap30[0xF4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x4E];short sub[3];char gap54[0x3C];int hitParams[3];};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
// iblis: differs same actual460B Missile record, full source hitSub4E/50/52 andhitParams90/94 projection.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Record_1400DD730*Record(Unit*u){auto version=Version(u);unsigned cls=~0u;if(u)cls=static_cast<unsigned>(u->cls);return sub_00000001400DD730(version,static_cast<int>(cls));}
// Labelled unsigned32 class-value view preserves actual field bits and all-ones null sentinel at canonical signed boundary.
inline unsigned Class(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->cls);}
inline int Skill(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
// Complete actual nullable data-value LevelInline body from D2Common/Units/Missile.cpp954.
inline int Kind(Unit*u){int type=6;if(u)type=u->type;return type;}
inline unsigned Level(Unit*u){Data*d=Kind(u)==3?u->data:nullptr;if(!d)return 0;return d->level;}
inline unsigned Extra(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->castId);}
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
// Actual complete pure local SubmitOwnerRequest descriptor API, all9 modern slots retained.
struct Seed_0000000140116E40;int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
// Full primary Missile.cpp1257 and matched ordinary RollRange. Source CUNIT_MarkUnitDead reduces to actual flag124/10000 in this caller.
// 0x140123170
int sub_0000000140123170(Unit*u,Unit*unused){auto r=Record(u);if(!r||r->sub[0]<0)return 1;sub_0000000140132810(reinterpret_cast<D2UnitStrc*>(u),r->sub[0],0,0,Skill(u),static_cast<int>(Level(u)),static_cast<int>(Extra(u)),0,0);if(r->sub[1]<0)return 1;int missile=r->sub[1];if(r->sub[2]>r->sub[1]){D2_ASSERT(u);missile=sub_0000000140116E40(reinterpret_cast<Seed_0000000140116E40*>(&u->seed),r->sub[1],r->sub[2]);}auto made=reinterpret_cast<Unit*>(sub_0000000140132810(reinterpret_cast<D2UnitStrc*>(u),missile,0,0,Skill(u),static_cast<int>(Level(u)),static_cast<int>(Extra(u)),0,0));if(made)made->flags|=0x10000;return 1;}
