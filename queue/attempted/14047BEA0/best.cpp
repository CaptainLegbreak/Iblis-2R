// Full primary SkillMonst2510/2554 source-anchored148/149; actual component10/11 bytes12/13 and retail asserts preserved.
// Full primary SkillSor436, source-anchored SkillSrvDo17. Current initializer callback encoding is mode1 at70 plus argument74 (not old pointer), within actual98B params.
// Actual ordinarymissilehit table14164DB40 slot51VolcanoDebris, completeCodex005AC870.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct MonsterData{char gap[8];unsigned char component[16];};
struct D2UnitStrc{int type,classId,id,mode;union{MissileData* missileData;MonsterData*monsterData;};char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x34];unsigned flags;unsigned flagsEx,context;};
struct Record_1400DD730{char gap0[0x30];short srvDmg;char gap32[0x14];short hitSub[4];char gap4e[0x22];int hitParam[3];char gap7c[0x54];unsigned hitFlags;unsigned short resultFlags;char gapd6[0xda];unsigned char trigger,triggerType;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actualfullsubmitted3772D0 definition proves typedgame/pointerresult; older weakvoiddecls contradicted bycomplete definition.
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->skill;}return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->level;}return 0;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
__forceinline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}

struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(MissileParams)==0x98,"actualparameterextent");
D2UnitStrc* sub_0000000140407790(D2GameStrc*,MissileParams*); // 0x0000000140407790
// iblis: differs actualtypedgameplay parameters samecanonical2argCreateMissile ABI/98Bblock.
inline unsigned Context(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->context;}


struct Record_1401B7560{char gap0[0x24];unsigned flags0;char gap28[0x40];short srvMissileA;char gap6a[0x126];int calc[4];char gap1a0[0x14c];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs actual fullsubmitted06CD90 definition returns canonical Record_1401B7560*, older weakvoid declarations lose known typed record.
int sub_00000001402C1610(unsigned char,D2UnitStrc*,int,int,int); // 0x00000001402C1610
// iblis: differs same proven version-leading five-slot actual skill formula ABI, typed ordinary unit pointer.
struct D2DataTablesStrc{char gap[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual canonical16Bslot, observed signed missile-count prefix1160 retained as exact443D90.
__forceinline int MissileCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables->missileCount;}
inline void SetSkillFlag(D2UnitStrc*u){if(u)u->flags|=0x40;}


int sub_00000001404495E0(D2UnitStrc*,int); // 0x00000001404495E0
// Full primary SkillAss1573 progressive-missile selection role, current caller/argument order; opaque unchanged.

int sub_00000001403B4750(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x00000001403B4750
// Positive complete Skills.cpp2267 GetXAndYFromTargetUnit ordinary gameplay output role; no opaque body work.

void* sub_0000000140378760(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
// Ordinary source-known target refresh kept opaque; current caller ignores RAX and reads actual physical path target.
D2UnitStrc* sub_00000001403AF750(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x00000001403AF750
// Same exact current context-sixth eleven-slot creator as26,139,3,5; all actual zeros retained.
inline DynamicPath* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline D2UnitStrc* PathTarget(D2UnitStrc*u){auto p=UnitPath(u);if(!p)return nullptr;auto target=static_cast<D2UnitStrc*>(p->targetUnit);return target!=u?target:nullptr;}
inline unsigned char Component(D2UnitStrc*u,int index){if(u&&u->type==1&&u->monsterData)return u->monsterData->component[index];return 0;}
// Complete primary Skills.cpp2330 CreateMissileFromOrigin, no quantity call when true original bSkipCheck0. No body inspection of opaque creators.
inline D2UnitStrc* Origin(D2GameStrc*g,D2UnitStrc*u,int missile,int skill,int level,int context){MissileParams params={};params.flags=0x420;params.owner=u;params.origin=u;params.skillId=skill;params.skillLevel=level;params.castId=context;params.x=GetX(u);params.y=GetY(u);params.missileId=missile;if(!sub_00000001403B4750(g,u,&params.targetX,&params.targetY))return nullptr;return sub_0000000140407790(g,&params);}

// 0x000000014047BEA0
int sub_000000014047BEA0(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto rec=sub_000000014006CD90(g->version,skill);if(!rec)return 0;sub_0000000140378760(g,u);if(!PathTarget(u))return 0;int missile=rec->srvMissileA;if(missile<0||missile>=MissileCount(g->version))return 0;missile+=Component(u,11);if(missile>=MissileCount(g->version)||!sub_00000001400DD730(g->version,missile))return 0;SetSkillFlag(u);if(rec->flags0&2)Origin(g,u,missile,skill,level,Context(u));else sub_00000001403AF750(g,missile,u,skill,level,Context(u),0,0,0,0,0);return 1;}
