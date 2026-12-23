// Actual ordinary missile hit table14164DB40 slot6 SpawnMonster, complete Codex MissMode.cpp 005AA1C0.
#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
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
inline int MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->level;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)ceilf(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
D2UnitStrc* sub_0000000140360920(D2GameStrc*,D2ActiveRoomStrc*,int,int,int,int,unsigned short); // 0x0000000140360920
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// Actual complete primary SpawnPresetMonster gameplay role andcurrentsevenphysicalargs, seventhWORD0retained; no bodyinspection/reconstruction.
struct D2DataTablesStrc{char gap[0xf98];int monsterCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs real sameversion-slot tableprefix exposing observedDWORDmonsterCountF98, canonical16Bslot layoutunchanged.
inline int MonsterCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables->monsterCount;}
// 0x00000001403F8C40
int sub_00000001403F8C40(D2GameStrc*g,D2UnitStrc*u,D2UnitStrc*){auto rec=sub_00000001400DD730(g->version,ClassId(u));if(!rec)return 1;int id=rec->hitParam[0];if(id>=0&&id<MonsterCount(g->version)){int mode=1;if(rec->hitParam[1]>=0&&rec->hitParam[1]<16)mode=rec->hitParam[1];int y=GetY(u);int x=GetX(u);auto room=UNITS_GetRoom(u);sub_0000000140360920(g,room,id,x,y,mode,0);}return 1;}
