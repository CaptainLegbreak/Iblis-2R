// Full primary MISSMODE Hit58 BaalTauntLightningControl.
// Actual ordinarymissilehit table14164DB40 slot51VolcanoDebris, completeCodex005AC870.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x10];Seed seed;char gap30[8];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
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

struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[0x2c];};
static_assert(sizeof(MissileParams)==0x98,"actualparameterextent");
D2UnitStrc* sub_00000001403AEEA0(D2GameStrc*,MissileParams*); // 0x00000001403AEEA0
// iblis: differs actualtypedgameplay parameters samecanonical2argCreateMissile ABI/98Bblock.
inline unsigned Context(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->context;}


// Full ordinary noncryptographic gameplay seed APIs, actual unsigned Limited return chain D2Seed.h.
__forceinline unsigned long long Roll(Seed*s){unsigned long long value=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}
inline void InitLow(Seed*s,int value){s->low=value;s->high=666;}
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
// non-original: common positive-range and modulus classification for the two actual independent game-seed draws; identical state transitions and output range, no extra draws.
// 0x00000001403A71C0
int sub_00000001403A71C0(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*){auto rec=sub_00000001400C5F30(g->version,ClassId(u));if(!rec||rec->hitSub[0]<0)return 1;auto owner=SUNIT_GetOwner(g,u);if(!owner)return 1;int seedX=GetX(u);InitLow(&u->seed,seedX);int param=D2_MAX(1,rec->hitParam[0]);int x=GetX(u);int y=GetY(u);int range=2*param+1;unsigned rx=0,ry=0;if(range>0){if((range-1)&range){rx=(unsigned)Roll(&u->seed)%range;ry=(unsigned)Roll(&u->seed)%range;}else{rx=Roll(&u->seed)&(range-1);ry=Roll(&u->seed)&(range-1);}}int tx=x+rx-param;int ty=y+ry-param;MissileParams params={};params.flags=32;params.owner=owner;params.origin=u;params.skillId=MISSILE_GetSkill(u);params.skillLevel=MISSILE_GetLevel(u);params.castId=Context(u);params.missileId=rec->hitSub[0];params.targetX=tx;params.targetY=ty;sub_00000001403AEEA0(g,&params);return 1;}



