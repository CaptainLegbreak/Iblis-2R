#include "D2Assert.h"
struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct Skill{char gap0[0x24];int targetX,targetY,targetClass;};struct SkillList{Skill*first,*left,*right,*used;};struct Unit{int type,cls;char gap8[0x30];Path*path;char gap40[0xC0];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical opaque names retained. Actual Path+70 returnedpointer is consumed
// as Unit by this source-validated callback, not an original Room identityclaim.
struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc*,int); // 0x140294290
struct Record_14006CAE0{char gap0[0x68];short corpseSelectable;};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs same actual MonStats record consumed current corpse-selectable68.
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->coords.y;default:if(u->path)return u->path->y;return 0;}}
Unit*sub_0000000140073B10(int); // 0x140073B10
// Known ordinary public CUNIT_GetPlayerUnit API remains DECLARATION ONLY.
// Protected implementation never read, reconstructed, included or executed.
extern int g_PlayerIndex; // 0x141EBE5EC
// Actual modern local-player selector passed to that opaque API, no schema claim.
// Source-validated classicClientStart21, complete SkillDesc_004E1FF0.cpp1706.
// 0x1401FCD20
int sub_00000001401FCD20(Unit*u,int skillId,int skillLevel){auto skill=Used(u);if(!skill)return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;if(u==sub_0000000140073B10(g_PlayerIndex)&&!sub_0000000140294290(reinterpret_cast<D2UnitStrc*>(target),0))return 0;skill->targetX=X(target);skill->targetY=Y(target);skill->targetClass=target?target->cls:-1;return 1;}

