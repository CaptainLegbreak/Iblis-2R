// Full primary SrvDmg12 plus actual ResetDamageParams full body.
// Actual ordinarymissilehit table14164DB40 slot51VolcanoDebris, completeCodex005AC870.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct StatList;
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0x48];StatList* stats;char gap90[0x58];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;char gap130[0x8d];unsigned char version;};
struct Record_1400C5F30{char gap0[0x30];short srvDmg;char gap32[0x14];short hitSub[4];char gap4e[0x22];int hitParam[3];char gap7c[0x20];int dmgParam[5];char gapb0[4];unsigned dmgCalc;char gapb8[0x54];unsigned char elem;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
// iblis: differs actualfullsubmitted3772D0 definition proves typedgame/pointerresult; older weakvoiddecls contradicted bycomplete definition.
int sub_0000000140399200(D2GameStrc*,D2UnitStrc*); // 0x0000000140399200
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_000000014032BC80(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->skill;}return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->level;}return 0;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}


// Non-original named scalar view of proved real Damage180 fields, no object construction or changed ownership.
struct D2DamageStrc{unsigned hitFlags,resultFlags,hitClass;char gapc[0xc];int physical;char gap1c[4];int fire,burn,burnLen,lightning,magic,cold,poison,poisonLen;char gap40[0xd8];int coldLen,freezeLen,lifeLeech,manaLeech,staminaLeech,stunLen;char gap130[0x50];};
static_assert(sizeof(D2DamageStrc)==0x180,"actual damage extent");
// Complete primary DATATBLS_ApplyRatio, preserve all integer overflow-avoidance branches.
__forceinline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return(int)(value*(long long)multiplier/divisor);return multiplier*(value/divisor);}if(multiplier>0x10000){if(divisor>(multiplier>>4))return(int)(value*(long long)multiplier/divisor);return value*(multiplier/divisor);}return multiplier*value/divisor;}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))

int MissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x000000014028D750
// iblis: differs complete ordinary MISSILE_EvaluateMissileFormula caller role proves currentversion-leading six-slot ABI as submitted Hit9; opaque unchanged.
namespace DamageAdd {__declspec(noinline) static void Add(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*,int);}
// Actual independently submitted296B AddDamageValue body; private linkage exposes genuine no-target-use clobbers.
// 0x0000000140398870
void DamageAdd::Add(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*,D2DamageStrc*d,int amount){if(u){auto rec=sub_00000001400C5F30(g->version,u->classId);unsigned char kind=rec?rec->elem:0;switch(kind){case 0:d->physical+=amount;break;case 1:d->fire+=amount;break;case 2:d->lightning+=amount;break;case 3:d->magic+=amount;break;case 4:d->cold+=amount;break;case 5:d->poison+=amount;break;case 6:d->lifeLeech+=amount;break;case 7:d->manaLeech+=amount;break;case 8:d->staminaLeech+=amount;break;case 9:d->stunLen+=amount;break;case 11:d->burn+=amount;break;case 12:d->cold=amount;break;}}}
// iblis: differs actual submitted AddDamageValue five physical args, real damage field layout retained.

inline unsigned char Elem(D2GameStrc*g,D2UnitStrc*u){auto rec=sub_00000001400C5F30(g->version,u->classId);return rec?rec->elem:0;}
inline void Reset(D2GameStrc*g,D2UnitStrc*u,D2DamageStrc*d){if(!u)return;d->hitFlags&=~0x700;d->physical=0;d->fire=0;d->lightning=0;d->magic=0;d->cold=0;d->poison=0;d->lifeLeech=0;d->manaLeech=0;d->staminaLeech=0;d->stunLen=0;d->burn=0;switch(Elem(g,u)){case 5:d->coldLen=0;d->freezeLen=0;d->burnLen=0;break;case 11:d->coldLen=0;d->poisonLen=0;d->freezeLen=0;break;default:d->coldLen=0;d->freezeLen=0;case 4:d->poisonLen=0;d->burnLen=0;break;case 12:d->poisonLen=0;d->burnLen=0;break;}}
int sub_0000000140398210(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x0000000140398210
// Complete primary GetDamageValue ordinary fourarg role already used in independently exact FireHead; no opaque body/clobber reconstruction.

// 0x00000001403A7880
void sub_00000001403A7880(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*target,D2DamageStrc*damage){auto rec=sub_00000001400C5F30(g->version,ClassId(u));if(!rec)return;unsigned calc=rec->dmgCalc;auto owner=SUNIT_GetOwner(g,u);int percentage=MissileFormula(g->version,u,owner,calc,-1,-1);if(percentage<=0)return;percentage=D2_MIN(percentage,100);int value=Ratio(damage->physical,percentage,100);value=D2_MIN(value,damage->physical);value+=sub_0000000140398210(g,u,target,damage);Reset(g,u,damage);DamageAdd::Add(g,u,target,damage,value);}
