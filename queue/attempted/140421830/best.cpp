// non-original: Win64 pointer identity representation of actual self exclusion, validated exact in GetXY/Jab, no added reads.
// Full SkillAma005DB6A0 primary/current known item weapon-class and init-mode4 ABI.
// Full primary SkillAss2550, source-anchored SrvDo43.
// Full primary SkillSor436, source-anchored SkillSrvDo17. Current initializer callback encoding is mode1 at70 plus argument74 (not old pointer), within actual98B params.
// Actual ordinarymissilehit table14164DB40 slot51VolcanoDebris, completeCodex005AC870.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x34];unsigned flags;unsigned flagsEx,context;char gap130[0x8d];unsigned char version;};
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



struct Record_1401B7560{char gap[0x68];short srvMissileA,srvMissileB;char gap6c[0x124];int calc[4];char gap1a0[0x14c];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs actual fullcanonical record pointer and fields within2EC bytes.
int sub_000000014028D240(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
// iblis: differs same true ordinary Unit pointer prefix as canonical Object_1401B5340, all five physicalargs unchanged.
void sub_000000014032D070(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs actual completecaller passes gameRCX/unitRDX before target read, older singleformal declaration cannot describe the observed two-slot call; return unused.
int sub_0000000140368A20(D2GameStrc*,D2UnitStrc*,int*,int*); // 0x0000000140368A20
void* sub_000000014023B720(void*); // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x000000014022D2B0
struct Tables{char gap[0x1160];int count;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actualcanonical16Bslot, exposed observed signedDWORDcount1160.
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){sub_000000014032D070(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto word=reinterpret_cast<unsigned long long>(path->targetUnit);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
inline unsigned short WeaponClass(D2UnitStrc*u){auto item=static_cast<D2UnitStrc*>(sub_000000014023B720(u));if(!item)return 0;return sub_000000014022D2B0(item->version,item->classId);}
// 0x0000000140421830
int SKILLS_SrvDo010_GuidedArrow_BoneSpirit(D2GameStrc*g,D2UnitStrc*u,int skill,int level){
 if(u)u->flags|=0x40;auto rec=sub_0000000140067390(g->version,skill);if(!rec)return 0;
 auto target=Target(g,u);int x,y;if(!sub_0000000140368A20(g,u,&x,&y))return 0;
 int param=sub_000000014028D240(g->version,u,rec->calc[0],skill,level);int missile=rec->srvMissileA;
 if(WeaponClass(u)!=1&&rec->srvMissileB>=0)missile=rec->srvMissileB;
 if(missile<0||missile>=MissileCount(g->version))return 0;
 MissileParams p={};p.skillId=skill;p.flags=0x20;p.owner=u;p.origin=u;p.target=target;p.skillLevel=level;p.targetX=x;p.targetY=y;p.missileId=missile;
 if(param)p.initMode=4;p.initArg=param;if(!target)p.flags=0x420;
 auto created=sub_00000001403AEEA0(g,&p);if(created){if(target)SetTargetX(created,1);else SetTargetX(created,2);
 const short dx=x-GetX(u);const short dy=y-GetY(u);SetTargetY(created,dx+(dy<<16));}
 return 1;
}
