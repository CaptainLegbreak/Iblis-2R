#include "D2Assert.h"
// Full SkillItem_005FD850.cpp272..324 plus target/last-attacker helpers; all12 inputs retained.
struct D2UnitStrc;
struct Path {char prefix[0x10];unsigned short targetX,targetY;char gap14[0x70-0x14];D2UnitStrc*target;int targetType,targetId;};
struct D2UnitStrc {int type,cls,id,mode;char gap10[0x28];Path*path;char gap40[0xF0-0x40];int lastType,lastGuid;char gapF8[0x124-0xF8];unsigned flags,flagsEx,castId;char gap130[0x1BD-0x130];unsigned char version;};
struct D2GameStrc {char prefix[0x106];unsigned char version;char gap107[0x16C-0x107];unsigned castId;};
struct Record_1401B7560 {char prefix[0x28];unsigned flags;char gap2C[0x178-0x2C];unsigned char itemTarget;char gap179[0x20A-0x179];unsigned short itemEffect;char tail[0x2EC-0x20C];};
struct SkillsTxt_140249B40;
Record_1401B7560*Skills(unsigned char,int); // 0x0000000140067390
bool Eligible(D2UnitStrc*,const SkillsTxt_140249B40*); // 0x0000000140249B40
void Validate(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
int FirstX(D2UnitStrc*); // 0x0000000140236BE0
int FirstY(D2UnitStrc*); // 0x0000000140236C40
__declspec(noinline) static void SetPosition(D2UnitStrc*,unsigned short,unsigned short);
// Full independently matched setter source, not an assumed preservation contract.
// 0x0000000140236B70
static void SetPosition(D2UnitStrc*u,unsigned short x,unsigned short y){D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(path){path->targetX=x;path->targetY=y;path->target=nullptr;}}
struct Unit_140237D10;struct Link_140237D10;
void SetTarget(Unit_140237D10*,Link_140237D10*); // 0x0000000140237D10
D2UnitStrc*Lookup(D2GameStrc*,int,unsigned); // 0x000000014032BC80
int FindPosition(void*,D2UnitStrc*,int,int); // 0x000000014041F130
D2UnitStrc*FindCorpse(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014036A730
int Start(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x0000000140365D70
int Execute(D2GameStrc*,D2UnitStrc*,int,int,int,int,int); // 0x00000001403660C0
// iblis: differs Complete primary SKILLS_ExecuteSkill returns int; owned current caller stores EAX and returns it. All seven inputs retained; legacy void declaration ignored this return.
static __forceinline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
static __forceinline Path*Dynamic(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
static __forceinline D2UnitStrc*Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);auto p=Dynamic(u);auto target=p?p->target:nullptr;if(target!=u)return target;return nullptr;}
// Canonical matched setter uses legacy Unit/Link names; both point at actual Unit with type0/id8.
static __forceinline void Set(D2UnitStrc*u,D2UnitStrc*t){SetTarget((Unit_140237D10*)u,(Link_140237D10*)t);}
static __forceinline D2UnitStrc*LastAttacker(D2GameStrc*g,D2UnitStrc*u){D2_ASSERT(u);if(u->flagsEx&0x20000)return Lookup(g,u->lastType,u->lastGuid);return nullptr;}
static __forceinline int CorpseTarget(D2GameStrc*g,D2UnitStrc*u,int skill,int level,int*type,int*guid){auto target=FindCorpse(g,u,Target(g,u),skill,level);if(!target)return 0;Set(u,target);if(type){*type=target->type;*guid=target->id;}return 1;}
static __forceinline int LastTarget(D2GameStrc*g,D2UnitStrc*u,int unused1,int unused2,int*type,int*guid){if(!Target(g,u)){auto target=LastAttacker(g,u);Set(u,target);if(type){int kind=6;if(target)kind=target->type;*type=kind;unsigned id;if(!target)id=0xFFFFFFFFu;else id=target->id;*guid=id;}}return 1;}
// 0x000000014041F2E0
int sub_000000014041F2E0(D2GameStrc*g,D2UnitStrc*u,int skill,int level,D2UnitStrc*target,int x,int y,int*outType,int*outGuid,int*outX,int*outY,int itemParam){
 auto record=Skills(g->version,skill);if(!skill)return 0;if(!record->itemEffect)return 0;
 // Actual modern eligibility branch is independently MATCHED290A90, kept opaque.
 if(record->flags&2){auto unitRecord=Skills(Version(u),skill);if(!Eligible(u,(const SkillsTxt_140249B40*)unitRecord))return 0;}
 auto oldTarget=Target(g,u);int oldX=FirstX(u),oldY=FirstY(u);
 // Current retail saves the wholeDWORD then tests bit6 only, the same original logical flag.
 unsigned oldFlags=u->flags;
 if(target)Set(u,target);else SetPosition(u,(unsigned short)x,(unsigned short)y);
 if(outType){*outType=6;*outGuid=-1;}if(outX){*outX=0;*outY=0;}
 unsigned savedCastId=u->castId;int result=0;
 switch(record->itemTarget){
 case 1:Set(u,u);if(outType){*outType=u->type;*outGuid=u->id;}break;
 case 2:if(!FindPosition(g,u,skill,level))goto restore;if(outX)*outX=FirstX(u);if(outY)*outY=FirstY(u);break;
 case 3:if(!CorpseTarget(g,u,skill,level,outType,outGuid))goto restore;break;
 case 4:if(!LastTarget(g,u,skill,level,outType,outGuid))goto restore;break;
 }
 {
 // Current local cast-id scope. Unsigned counter spelling preserves all32 bits and wrap without overflow assumptions.
 unsigned next=g->castId==0x7FFFFFFEu?1u:g->castId+1u;g->castId=next;u->castId=next;
 if((record->flags&4)&&!Start(g,u,skill,level,1))goto restore;
 result=Execute(g,u,skill,level,0,1,itemParam);
 }
 restore:u->castId=savedCastId;
 if(oldTarget)Set(u,oldTarget);else SetPosition(u,(unsigned short)oldX,(unsigned short)oldY);
 if(oldFlags&0x40)u->flags|=0x40;else u->flags&=~0x40u;
 return result;
}
