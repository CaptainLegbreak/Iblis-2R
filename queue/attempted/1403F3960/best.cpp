// non-original: real round-up entry placeholder (names.csv) uses identical float ABI without builtin math purity assumptions; knownceil role from independentlyexact401AE0, no body reconstructed.
// Known ordinary missile srvdo table14164D980 source group14/15/16, full Codex MissMode.cpp.
#include "D2Assert.h"
extern "C" float __cdecl sub_00000001415A72F8(float); // 0x00000001415A72F8
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct DynamicPath{unsigned short unused,x,unused4,y;char gap08[8];unsigned short targetX,targetY;char gap14[0x5c];void* targetUnit;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0x20];union{DynamicPath* path;StaticPath* staticPath;};char gap40[0xa8];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx,context;};
struct Record_1400DD730{char gap[0x3a];short subMissile;char gap3c[0x20];int param0,param1;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs same physical missile record prefix, exposing true fields3A/5C/60 insidecanonical1CCbyteextent.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs full93847collision463100/currentbasic1 establish actualtwoarg intresult vsweakvoidlegacydecl.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->classId;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline unsigned MISSILE_GetSkill(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->skill;}
inline unsigned MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->level;}
inline int Remaining(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->totalFrames-(int)sub_00000001415A72F8(data->currentFrame/40.0f);}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}
inline int TargetY(D2UnitStrc*u){auto p=TargetField(u,0x34);if(!p)return 0;return *p;}
inline void SetTargetX(D2UnitStrc*u,int x){auto p=TargetField(u,0x30);if(p)*p=x;}
inline void SetTargetY(D2UnitStrc*u,int y){auto p=TargetField(u,0x34);if(p)*p=y;}
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}

using SkillDo=int(*)(D2GameStrc*,D2UnitStrc*,int,int);
extern SkillDo gSkillDo[191]; // 0x000000014164C9F0
inline unsigned Context(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->context;}
// Actual four-arg gameplay table dispatch with existing retail cast-context publication/restoration; no callback bodies inspected.
inline void SKILLS_ExecuteServerDoFunction(D2GameStrc*g,D2UnitStrc*u,int fn,int skill,int level,unsigned context){if(fn<0||fn>190)return;auto callback=gSkillDo[fn];if(!callback)return;if(!u){callback(g,u,skill,level);}else{auto saved=u->context;u->context=context;callback(g,u,skill,level);u->context=saved;}}
// 0x00000001403F3960
int sub_00000001403F3960(D2GameStrc*g,D2UnitStrc*u){auto rec=sub_00000001400DD730(g->version,ClassId(u));if(!rec)return 2;int period=rec->param0<1?1:rec->param0;if(Remaining(u)%period)return sub_00000001403F17D0(g,u);int skill=MISSILE_GetSkill(u);int level=MISSILE_GetLevel(u);if(skill>0&&level>0){SKILLS_ExecuteServerDoFunction(g,u,rec->param1,skill,level,Context(u));return sub_00000001403F17D0(g,u);}return 2;}

