#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2GameStrc;
struct StatList;
struct StatRecord;
struct Record_1400DD5D0;
struct D2UnitStrc;
struct Path{unsigned short unknown0,x,unknown4,y;char gap8[8];int staticX,staticY;char gap18[0x58];D2UnitStrc*target;};
struct D2UnitStrc{int dwUnitType,classId;char gap8[0x30];Path*pDynamicPath;char gap40[0x48];StatList*stats;char gap90[0x12D];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x10];int attackBonus;char gap5C[8];int quantityMatched;int castId;char gap6C[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(D2MissileStrc)==152,"actualparameterextent");
D2UnitStrc*Create(D2GameStrc*,D2MissileStrc*); // 0x1403AEEA0
bool sub_000000014023D910(D2UnitStrc*); // 0x14023D910
void Validate(D2GameStrc*,D2UnitStrc*); // 0x14032D070
// iblis: differs completeverified3B4750/currentcaller retain both actualgameRCX/unitRDX for ordinary target validation API; body missing/opaque, no implementation or returnclaim.
bool ResolveProjectileAim(D2UnitStrc*,D2UnitStrc*,int,int,int*,int*); // 0x1402946A0
int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x140368A20
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
void*Weapon(void*); // 0x14023B720
struct Unit;
bool sub_000000014028FC10(Unit* pUnit, Unit* pItem);   // 0x000000014028FC10
int sub_0000000140363F40(void*,void*,bool); // 0x140363F40
// iblis: differs actualQuantity-consumption returnEAX is tested >0 in this completeknowncaller and primarySKILLS_ConsumeWeaponOrAmmoQuantity; older3AF410 voidview discardedrealresult. Allthreeactualinputs retained, opaque unchanged.
int SKILLS_GetToHitFactor(D2UnitStrc*,int,int); // 0x14024BD10
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticX;default:if(u->pDynamicPath)return PathX(u->pDynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticY;default:if(u->pDynamicPath)return PathY(u->pDynamicPath);return 0;}}
inline Path*UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
// Sameactualselftarget uintptridentity boundary independentlyexact3B4750; no fabricatedtagbit or extraaccess.
inline D2UnitStrc*Target(Path*p,D2UnitStrc*self){if(!p)return nullptr;auto value=reinterpret_cast<unsigned long long>(p->target);return value!=reinterpret_cast<unsigned long long>(self)?reinterpret_cast<D2UnitStrc*>(value):nullptr;}
inline int TotalToHit(D2UnitStrc*u){auto stats=u->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(u->version,19);if(!record)return 0;return GetTotal(stats,19<<16,reinterpret_cast<StatRecord*>(record));}
// FullprimarySkills2286 old56ECB0 +exactThrow3B16C0 proves11modernslots(context6). Modernpredictiveaim branch is ordinaryopaque6inputAPI provenbyexact1B7840, validationAPI unchanged; modernquantityMatched64 andattackBonus58 are actuallocalobservedparameterfields (notclaimedoriginalnames). Allgameplaydependenciesopaque andallactualinputs preserved.
// 0x140363A40
D2UnitStrc*sub_0000000140363A40(D2GameStrc*g,int missile,D2UnitStrc*u,int skill,int level,int context,int x,int y,int targetX,int targetY,int checkQuantity){D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=u;p.x=(int)((unsigned)x+(unsigned)X(u));p.y=(int)((unsigned)y+(unsigned)Y(u));p.skillId=skill;p.skillLevel=level;p.castId=context;p.missileId=missile;
if(targetX&&targetY){p.targetX=targetX;p.targetY=targetY;}else{bool aimed=false;if(sub_000000014023D910(u)){Validate(g,u);auto target=Target(UnitPath(u),u);if(target)aimed=ResolveProjectileAim(u,target,p.missileId,p.skillLevel,&p.targetX,&p.targetY);}if(!aimed&&!sub_0000000140368A20(g,u,&p.targetX,&p.targetY))return nullptr;}
if(!p.targetX||!p.targetY)return nullptr;if(u->dwUnitType==1){int hit=TotalToHit(u);if(hit){p.attackBonus=hit;p.flags|=0x1000;}}
if(u->dwUnitType==0){if(checkQuantity){bool matched=false;auto weapon=Weapon(u);p.flags|=0x10000;if(sub_000000014028FC10((Unit*)u, (Unit*)weapon)){p.quantityMatched=1;matched=true;}if(sub_0000000140363F40(g,u,matched)<=0)return nullptr;}int hit=SKILLS_GetToHitFactor(u,skill,level);if(hit){p.attackBonus=hit;p.flags|=0x1000;}}
return Create(g,&p);}
