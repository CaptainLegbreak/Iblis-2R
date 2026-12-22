#include "D2Assert.h"
struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct Skill{char gap0[0x24];int targetX,targetY,targetClass;};struct SkillList{Skill*first,*left,*right,*used;};struct Unit{int type,cls;char gap8[0x30];Path*path;char gap40[0xC0];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical opaque names retained. Actual Path+70 returnedpointer is consumed
// as Unit by this source-validated callback, not an original Room identityclaim.
struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc*,int); // 0x140294290
struct Linked_14006CB50;
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex); // 0x000000014006CB50
struct Flags_14006CB50{char gap0[5];unsigned char nFlags;};
__forceinline int Bit(const Flags_14006CB50*r){if(r)return r->nFlags&0x10;return 0;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.y;default:if(u->path)return u->path->y;return 0;}}
// Source-validated classicClientStart20; complete primary Unknown_004F1430.cpp690.
// Current extra row corpse-selection flag and signed-lowword class lookup are
// labelled modern local projections, preserving observed actual accesses.
// 0x00000001401FAFF0
int sub_00000001401FAFF0(Unit*u,int skillId,int skillLevel){auto skill=Used(u);if(!skill)return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;if(!sub_0000000140294290(reinterpret_cast<D2UnitStrc*>(target),0))return 0;if(target->type!=1)return 0;auto record=reinterpret_cast<Flags_14006CB50*>(sub_000000014006CB50(target->version,target->cls));if(!Bit(record))return 0;skill->targetX=X(target);skill->targetY=Y(target);skill->targetClass=target->cls;return 1;}
