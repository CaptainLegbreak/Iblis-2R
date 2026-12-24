#include "D2Assert.h"
struct DynamicPath{unsigned short u0,x,u4,y;};
struct StaticPath{char unknown0[0x10];int x,y;};
struct Skill{char unknown0[0x24];int param1,param2;};
struct SkillList{char unknown0[0x18];Skill* used;};
struct Unit_14006C8A0{int nType;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char unknown40[0xC0];SkillList*skills;};
struct Room_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Full GfxUtil1042+ClientStart34 prove actual PathTarget is a Unit; retain existing opaque canonical pointer ABI whose legacy name says Room.
inline Unit_14006C8A0* Target(Unit_14006C8A0*u){return reinterpret_cast<Unit_14006C8A0*>(sub_000000014006C8A0(u));}
inline Skill* Used(Unit_14006C8A0*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(Unit_14006C8A0*u){switch(u->nType){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(Unit_14006C8A0*u){switch(u->nType){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
// Complete primary SkillsMon1133 with actual UsedSkill/coordinate helper source bodies.
// 0x1401BA2D0
int sub_00000001401BA2D0(Unit_14006C8A0*u,int skillId,int skillLevel){auto skill=Used(u);if(!skill)return 0;auto target=Target(u);if(!target)return 0;skill->param1=X(target);skill->param2=Y(target);return 1;}

