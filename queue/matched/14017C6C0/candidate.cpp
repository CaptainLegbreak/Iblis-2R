#include "D2Assert.h"
struct Path{char unknown0[0x34];int points;char unknown38[0x10];unsigned flags;char unknown4C[4];int type,previous;char unknown58[0x64];unsigned char maxDistance,distance;char unknownBE[6];int direction;};
struct Skill{char unknown0[0x14];unsigned flags;};
struct SkillList{char unknown0[0x18];Skill*used;};
struct Unit_14006C8A0{int nType;char unknown4[0x34];Path*path;char unknown40[0xC0];SkillList*skills;};
struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
void sub_0000000140225E40(Path*,int); // 0x140225E40
void sub_0000000140185B70(Unit_14006C8A0*,void*); // 0x140185B70
// iblis: differs same verified Unit prefix and actual DynamicPath pointer argument as matched1D08F0; opaque client path-calculation role unchanged.
inline Skill*Used(Unit_14006C8A0*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline Path*Dynamic(Unit_14006C8A0*u){D2_ASSERT(u);D2_ASSERT(u->nType!=5);return u->path;}
// Complete actual Path.cpp1400 distance helper with source-constant5.
inline void Distance(Path*p,unsigned char value){if(p){if(value>=0x4D)value=0x4D;p->maxDistance=value;p->distance=value;}}
// Complete primary Path.cpp1896 specialized source type1. Source table2110 flags1900 and direction0;
// neither prev-type nor prev-velocity mutation applies for1900. Both real previous-type assertions retained.
inline void Type1(Path*p){p->type=1;p->flags=0x1900|(p->flags&0xFFF800FFu);p->direction=0;D2_ASSERT(p->previous!=11);D2_ASSERT(p->previous!=8);}
// Full primary GfxUtil.cpp1130, all three actual input slots.
// 0x14017C6C0
int sub_000000014017C6C0(Unit_14006C8A0*u,int skillId,int skillLevel){if(!sub_000000014006C8A0(u))return 0;auto skill=Used(u);if(!skill)return 0;auto path=Dynamic(u);if(!path)return 0;Distance(path,5);sub_0000000140225E40(path,2);sub_0000000140185B70(u,path);if(path->points<=0){Type1(path);sub_0000000140185B70(u,path);if(path->points<=0)return 0;}skill->flags=1;return 1;}
