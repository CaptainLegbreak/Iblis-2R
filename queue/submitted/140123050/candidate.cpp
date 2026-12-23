// iblis: std:c++17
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
inline int Level(Unit*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->level;}
inline unsigned Extra(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->castId);}
int sub_0000000140122B40(D2UnitStrc*,int,int,int,int,int,int,int); // 0x140122B40
// Full source MISSILE_SpawnBurst1199 role; actual modern eight slots insert actorcastId6 before perStep7/mult8. Opaque unchanged.
// Full primary Missile.cpp1229, validated Hit1; second callback input genuinely unused, retained.
// 0x140123050
int sub_0000000140123050(Unit*u,Unit*unused){auto r=Record(u);if(r&&r->sub[0]>=0)sub_0000000140122B40(reinterpret_cast<D2UnitStrc*>(u),r->hitParams[0],0x109,Skill(u),Level(u),static_cast<int>(Extra(u)),r->hitParams[1],1);return 1;}
