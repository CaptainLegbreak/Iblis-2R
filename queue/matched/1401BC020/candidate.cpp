#include "D2Assert.h"
struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct Skill{char gap0[0x24];int targetX,targetY;};struct SkillList{Skill*first,*left,*right,*used;};struct Unit{int type,cls;char gap8[0x30];Path*path;char gap40[0xC0];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque names retained. Actual Path+70 returnedpointer is consumed
// as Unit by this source-validated callback, not an original Room identityclaim.
struct D2UnitStrc;
int sub_000000014024D2D0(D2UnitStrc*,int); // 0x14024D2D0
struct Record_1400670E0{char gap0[0x68];short corpseSelectable;};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// iblis: differs same actual MonStats record consumed current corpse-selectable68.
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.y;default:if(u->path)return u->path->y;return 0;}}
// Source-validated classicClientStart20; complete primary Unknown_004F1430.cpp690.
// Current extra row corpse-selection flag and signed-lowword class lookup are
// labelled modern local projections, preserving observed actual accesses.
// 0x1401BC020
int sub_00000001401BC020(Unit*u,int skillId,int skillLevel){auto skill=Used(u);if(!skill)return 0;auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(!target)return 0;if(!sub_000000014024D2D0(reinterpret_cast<D2UnitStrc*>(target),0))return 0;auto record=sub_00000001400670E0(target->version,static_cast<short>(target->cls));if(!record->corpseSelectable)return 0;skill->targetX=X(target);skill->targetY=Y(target);return 1;}
