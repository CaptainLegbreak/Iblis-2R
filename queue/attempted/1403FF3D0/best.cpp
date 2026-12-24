// Full primary SkillAss2096 SrvDo41. Non-original defined unsigned packing expresses original two16-bit target fields without signed-left-shift overflow.
#include <cstring>
// Full primary SkillAss1995 SrvDo37, game seed is ordinary noncryptographic gameplay RNG.
// Full primary SkillAss2550, source-anchored SrvDo43.
// Full primary SkillSor436, source-anchored SkillSrvDo17. Current initializer callback encoding is mode1 at70 plus argument74 (not old pointer), within actual98B params.
// Actual ordinarymissilehit table14164DB40 slot51VolcanoDebris, completeCodex005AC870.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x10];Seed seed;char gap30[8];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x34];unsigned flags;unsigned flagsEx,context;char gap130[0x84];unsigned char retailMarker1B4;};
struct Record_1400C5F30{char gap0[0x30];short srvDmg;char gap32[0x14];short hitSub[4];char gap4e[0x22];int hitParam[3];char gap7c[0x54];unsigned hitFlags;unsigned short resultFlags;char gapd6[0xda];unsigned char trigger,triggerType;};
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

struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(MissileParams)==0x98,"actualparameterextent");
D2UnitStrc* sub_00000001403AEEA0(D2GameStrc*,MissileParams*); // 0x00000001403AEEA0
// iblis: differs actualtypedgameplay parameters samecanonical2argCreateMissile ABI/98Bblock.
inline unsigned Context(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->context;}


struct Record_1401B7560{char gap[0x68];short srvMissileA;char gap6a[0x1a];int auraRange;char gap88[0x108];int calc[4];char gap1a0[0x14c];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs actual fullsubmitted06CD90 definition returns canonical Record_1401B7560*, older weakvoid declarations lose known typed record.
int sub_000000014028D240(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
// iblis: differs same proven version-leading five-slot actual skill formula ABI, typed ordinary unit pointer.
struct D2DataTablesStrc{char gap[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actual canonical16Bslot, observed signed missile-count prefix1160 retained as exact443D90.
inline int MissileCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables->missileCount;}
inline void SetSkillFlag(D2UnitStrc*u){if(u)u->flags|=0x40;}


int sub_00000001403FDFD0(D2UnitStrc*,int); // 0x00000001403FDFD0
// Full primary SkillAss1573 progressive-missile selection role, current caller/argument order; opaque unchanged.

int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x0000000140368A20
// Positive complete Skills.cpp2267 GetXAndYFromTargetUnit ordinary gameplay output role; no opaque body work.


int sub_00000001403FE140(D2GameStrc*,D2UnitStrc*,int,int); // 0x00000001403FE140
void sub_00000001403FE910(D2GameStrc*,D2UnitStrc*,unsigned,int,int,int,int,int,int); // 0x00000001403FE910
// Complete SkillAss1995 positive chargedbolt-ring role; actual currentseed moved to third physical slot, all nine args retained; opaque unchanged.
__forceinline unsigned Roll(Seed*s){unsigned long long value=(unsigned long long)s->high+(unsigned long long)s->low*0x6AC690C5;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return (unsigned)value;}

// Actual source Seed APIs for ordinary gameplay; same two-word transition, Limited32 return.
inline void Init(Seed*s,unsigned low){s->low=low;s->high=666;}
__forceinline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Roll(s)%maximum;return Roll(s)&(maximum-1);}

// 0x00000001403FF3D0
int sub_00000001403FF3D0(D2GameStrc*g,D2UnitStrc*u,int skill,int level){D2_ASSERT(u);Seed seed;Init(&seed,Roll(&u->seed));if(!sub_0000000140067390(g->version,skill))return 0;int x,y;if(!sub_0000000140368A20(g,u,&x,&y))return 0;int missile=sub_00000001403FDFD0(u,skill);if(missile<=0)return 0;int count=sub_00000001403FE140(g,u,skill,level);if(!count)return 0;MissileParams params;std::memset(&params,0,sizeof(params));params.x=x;params.flags=3;params.y=y;params.owner=u;params.missileId=missile;params.skillId=skill;params.skillLevel=level;for(int i=0;i<count;++i){params.targetX=Roll(&seed)%40-20;params.targetY=Roll(&seed)%40-20;if(!params.targetX&&!params.targetY)params.targetX=20;auto created=sub_00000001403AEEA0(g,&params);if(created){SetTargetX(created,seed.low);SetTargetY(created,(unsigned short)params.targetX+((unsigned)(unsigned short)params.targetY<<16));}}return 1;}
