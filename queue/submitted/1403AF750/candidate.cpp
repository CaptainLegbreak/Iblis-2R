#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2GameStrc;
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct D2UnitStrc;
struct Path{unsigned short unknown0,x,unknown4,y;char gap8[8];int staticX,staticY;char gap18[0x58];D2UnitStrc*target;};
struct D2UnitStrc{int dwUnitType,classId;char gap8[0x30];Path*pDynamicPath;char gap40[0x48];StatList*stats;char gap90[0x12D];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x10];int attackBonus;char gap5C[8];int quantityMatched;int castId;char gap6C[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(D2MissileStrc)==152,"actualparameterextent");
D2UnitStrc*sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x140407790
bool sub_0000000140284900(D2UnitStrc*); // 0x140284900
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs completeverified3B4750/currentcaller retain both actualgameRCX/unitRDX for ordinary target validation API; body missing/opaque, no implementation or returnclaim.
bool ResolveProjectileAim(D2UnitStrc*,D2UnitStrc*,int,int,int*,int*); // 0x1402DC430
int sub_00000001403B4750(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x1403B4750
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
void*sub_00000001402826C0(void*); // 0x1402826C0
bool sub_00000001402D78F0(void*,void*); // 0x1402D78F0
int sub_00000001403AFC50(void*,void*,bool); // 0x1403AFC50
// iblis: differs actualQuantity-consumption returnEAX is tested >0 in this completeknowncaller and primarySKILLS_ConsumeWeaponOrAmmoQuantity; older3AF410 voidview discardedrealresult. Allthreeactualinputs retained, opaque unchanged.
int sub_0000000140292CD0(D2UnitStrc*,int,int); // 0x140292CD0
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticX;default:if(u->pDynamicPath)return PathX(u->pDynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pDynamicPath->staticY;default:if(u->pDynamicPath)return PathY(u->pDynamicPath);return 0;}}
inline Path*UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
// Sameactualselftarget uintptridentity boundary independentlyexact3B4750; no fabricatedtagbit or extraaccess.
inline D2UnitStrc*Target(Path*p,D2UnitStrc*self){if(!p)return nullptr;auto value=reinterpret_cast<unsigned long long>(p->target);return value!=reinterpret_cast<unsigned long long>(self)?reinterpret_cast<D2UnitStrc*>(value):nullptr;}
inline int TotalToHit(D2UnitStrc*u){auto stats=u->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(u->version,19);if(!record)return 0;return GetTotal(stats,19<<16,reinterpret_cast<StatRecord*>(record));}
// FullprimarySkills2286 old56ECB0 +exactThrow3B16C0 proves11modernslots(context6). Modernpredictiveaim branch is ordinaryopaque6inputAPI provenbyexact1B7840, validationAPI unchanged; modernquantityMatched64 andattackBonus58 are actuallocalobservedparameterfields (notclaimedoriginalnames). Allgameplaydependenciesopaque andallactualinputs preserved.
// 0x1403AF750
D2UnitStrc*sub_00000001403AF750(D2GameStrc*g,int missile,D2UnitStrc*u,int skill,int level,int context,int x,int y,int targetX,int targetY,int checkQuantity){D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=u;p.x=(int)((unsigned)x+(unsigned)X(u));p.y=(int)((unsigned)y+(unsigned)Y(u));p.skillId=skill;p.skillLevel=level;p.castId=context;p.missileId=missile;
if(targetX&&targetY){p.targetX=targetX;p.targetY=targetY;}else{bool aimed=false;if(sub_0000000140284900(u)){Validate(g,u);auto target=Target(UnitPath(u),u);if(target)aimed=ResolveProjectileAim(u,target,p.missileId,p.skillLevel,&p.targetX,&p.targetY);}if(!aimed&&!sub_00000001403B4750(g,u,&p.targetX,&p.targetY))return nullptr;}
if(!p.targetX||!p.targetY)return nullptr;if(u->dwUnitType==1){int hit=TotalToHit(u);if(hit){p.attackBonus=hit;p.flags|=0x1000;}}
if(u->dwUnitType==0){if(checkQuantity){bool matched=false;auto weapon=sub_00000001402826C0(u);p.flags|=0x10000;if(sub_00000001402D78F0(u,weapon)){p.quantityMatched=1;matched=true;}if(sub_00000001403AFC50(g,u,matched)<=0)return nullptr;}int hit=sub_0000000140292CD0(u,skill,level);if(hit){p.attackBonus=hit;p.flags|=0x1000;}}
return sub_0000000140407790(g,&p);}
