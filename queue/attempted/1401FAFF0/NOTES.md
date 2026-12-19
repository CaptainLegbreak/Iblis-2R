
## 2r-lanes0406-esk (esk), 2026-12-19 15:35:19

Complete primary SkillsMon1199 StoreTargetInfo, Skills2306 SelectableSoft and Units2074 softmonster, CUnit601 rawflag helper, actual coordinate/UsedSkill bodies. All directdeps matched:076480target,294290Corpse(includeDead0),06CB50MonStats2 record. All3incoming/allactualoutgoing slots retained; no downstreambodywork. Seven bounded semantic bodies: literalnullablemask326norm; actuallookupinsidehelper326;rawtruthmask326;flatbool321;getterboundary321; labelled DWORD representationcmp324/16 differences; literalzero representationcmp324/FOUR differences. No qualifier/barrier/fakepadding/formal/uses/clobber/flag.
FINAL CURRENT SOURCE operationally exact324B after normal stock assert-message setup removal; ONLYFOUR RBXsave/restore home displacements differ: oursentry/current+30 vsnative+38, restall exact includingfull four-field/coord/flag control. Actual source hasTHREEinputs already, unlike prior33 mistake. No independent source frame contract; stopped ratherthan inventedformal/padding. Literalzero representation predicate compares fully initialized unsignedmaskedvalue bytes to4-byte allzero string (3explicitNUL+terminator), exactly equivalent zero test onWin64, labellednon-original. Localzerocomparator hoisted zeroEDX beforeAND; literalzero fixes nativephase. No sourceoriginalclaim forrepresentationmethod.
WARNING automaticbest metric favors raw328/native324 DIFF4 length over final331raw/324normalized FOUR homebyte differences. Toolrecords leftunchanged. Finalfaithful4homebyte source embeddedbelow and privatelyarchived; use this complete source asfuturefreshmechanism baseline, not assumedEQUAL. Officialpinned reference/stocknormalizer unchanged.
```cpp
#include "D2Assert.h"
struct DynamicPath{unsigned short u0,x,u4,y;};
struct StaticPath{char unknown0[0x10];int x,y;};
struct Skill{char unknown0[0x24];int param1,param2,param3;};
struct SkillList{char unknown0[0x18];Skill* used;};
struct Unit_140076480{int nType,classId;char unknown8[0x30];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char unknown40[0xC0];SkillList*skills;char unknown108[0xB5];unsigned char version;};
struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480*); // 0x140076480
// Full GfxUtil1042+ClientStart34 prove actual PathTarget is a Unit; retain existing opaque canonical pointer ABI whose legacy name says Room.
inline Unit_140076480* Target(Unit_140076480*u){return reinterpret_cast<Unit_140076480*>(sub_0000000140076480(u));}
inline Skill* Used(Unit_140076480*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(Unit_140076480*u){switch(u->nType){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(Unit_140076480*u){switch(u->nType){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct Linked_14006CB50{char unknown0[5];unsigned char flags5;};
Linked_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x14006CB50
int sub_0000000140294290(Unit_140076480*,int); // 0x140294290
// iblis: differs same actual Unit prefix as canonical D2UnitStrc; real includeDead0 retained.
// Complete Skills.cpp2306 SoftCorpse +Units.cpp2074 nullable monster and actual MonStats2 soft flag helper.
extern "C" int __cdecl memcmp(const void*,const void*,unsigned long long);
#pragma intrinsic(memcmp)
// non-original: compare the exact masked DWORD representation with zero; identical Boolean mask predicate, no alias or extra external access.
inline bool Flag(Linked_14006CB50*row,unsigned mask){unsigned value=row->flags5&mask;return memcmp(&value,"\0\0\0",sizeof(value))!=0;}
// Semantically flattened full Units2074/CUnit601 flag query; preserves nullable row guard and Boolean result.
inline int Soft(Unit_140076480*u){int type=u?u->nType:6;if(type!=1)return 0;auto row=sub_000000014006CB50(u->version,u->classId);if(!row)return 0;return Flag(row,0x10)!=0;}
inline int SelectableSoft(Unit_140076480*u){if(!sub_0000000140294290(u,0))return 0;return Soft(u)!=0;}// Full primary SkillsMon.cpp1199, all three real input slots retained.
// 0x1401FAFF0
int sub_00000001401FAFF0(Unit_140076480*u,int skillId,int skillLevel){auto skill=Used(u);if(skill){auto target=Target(u);if(target&&SelectableSoft(target)){skill->param1=X(target);skill->param2=Y(target);skill->param3=target->classId;return 1;}}return 0;}







```
