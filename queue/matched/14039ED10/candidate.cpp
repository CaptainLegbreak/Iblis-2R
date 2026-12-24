// Known ordinary missile srvdo table14164D980 source group14/15/16, full Codex MissMode.cpp.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
struct D2SeedStrc{unsigned low,high;};
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x34];unsigned flags;char gap4c[0x24];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x10];D2SeedStrc seed;char gap30[8];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
struct Record_1400C5F30{char gap[0x3a];short subMissile[3];char gap40[0x1c];int param[5];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
// iblis: differs actual full submitted3772D0 definition establishes typed game and pointer result; older void declarations are weak.
int sub_0000000140399200(D2GameStrc*,D2UnitStrc*); // 0x0000000140399200
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_000000014032BC80(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->skill;}return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->level;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}

// Actual ordinary game seed (not cryptographic): primary SEED_InitLowSeed writes low=value/high=666.
inline void SeedInit(D2SeedStrc*s,unsigned low){s->low=low;s->high=666;}
inline unsigned long long Roll(D2SeedStrc*s){auto value=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
inline unsigned Limited(D2SeedStrc*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Roll(s)%max;return Roll(s)&(max-1);}
inline DynamicPath* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline unsigned PATH_HasEnteredNewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}

struct MissileParams{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[0x2c];};
static_assert(sizeof(MissileParams)==0x98,"actualparameterextent");
D2UnitStrc* sub_00000001403AEEA0(D2GameStrc*,MissileParams*); // 0x00000001403AEEA0
// iblis: differs same actual twoarg missilecreator typedgameplay pointers/98B block with context68.

int sub_0000000140399930(D2GameStrc*,D2UnitStrc*); // 0x0000000140399930
void sub_00000001403AC520(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x00000001403AC520
// Actual primary slot3 cloudcollision and ordinary missilehit-handler roles, fullknown physicalargumentflow; opaque bodies.

// 0x000000014039ED10
int sub_000000014039ED10(D2GameStrc*g,D2UnitStrc*u){auto rec=sub_00000001400C5F30(g->version,ClassId(u));if(!rec)return 2;int frames=Remaining(u);int count=0;do{if(rec->subMissile[count]<0||rec->param[count+1]<=0)break;++count;}while(count<3);if(count<=0)return 2;if(frames<rec->param[0])return sub_0000000140399930(g,u);SeedInit(&u->seed,GetX(u));int index=Limited(&u->seed,count);if(frames%rec->param[index+1])return sub_0000000140399930(g,u);MissileParams params={};params.owner=SUNIT_GetOwner(g,u);params.origin=u;params.skillId=MISSILE_GetSkill(u);params.skillLevel=MISSILE_GetLevel(u);params.castId=u->context;params.missileId=rec->subMissile[index];auto sub=sub_00000001403AEEA0(g,&params);if(sub)sub_00000001403AC520(g,sub,nullptr,1);return sub_0000000140399930(g,u);}


