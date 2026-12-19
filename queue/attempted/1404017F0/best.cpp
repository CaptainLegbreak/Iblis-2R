#include "D2Assert.h"
extern "C" int memcmp(const void*,const void*,unsigned long long);
extern "C" float ceilf(float); // 0x00000001415A72F8
// Known opaque ordinary runtime: matched401AE0 explicitly proves ceilf at thisVA; source FramesLeft3BB1E0 independently uses RoundUpFrame/40.
struct Game{char pad[0x106];unsigned char version;};struct Unit;struct Path{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;char pad4C[0x24];Unit*target;};struct Static{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{Path*path;Static*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x20];int param[5];char pad70[0x4C];unsigned rangeCalc;char padC0[0x10C];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs equivalent known ordinary game/unit pointers and actual collision result/fulltwoformals.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
// Non-original unsigned low32classId representation preserves nullUINT_MAX and conversion to real inttableindex.
inline int Level(Unit*u){auto data=(u&&u->type==3)?u->data:nullptr;if(!data)return 0;return data->level;}
// Non-original DWORD value comparison boundary preserves observed generic coordinate getter paths after the frame guard.
inline int Frames(Unit*u){const unsigned missile=3;if(u&&memcmp(&u->type,&missile,4)==0){auto data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
// Non-original X specialization is valid after positive frame branch proves an ordinary missile (type3); Y remains the actual generic helper.
inline int X(Unit*u){if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline Path* GetPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int ReadStep(int*p){if(!p)return 0;return*p;}
inline int Step(Unit*u){if(u&&u->type==3&&u->data)return ReadStep(&u->data->step);return 0;}
// Non-original partial modern direction-value pointer view; same ordinary inherited step member proven by fullsupported458360.
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs actual ordinary game/unit typedpointer result with full3formals.
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
using Callback=int(*)(Game*,Unit*,Unit*,int,int);
int Area(Game*,Unit*,Unit*,int,int); // 0x0000000140401790
int First(Game*,Unit*,Unit*,int,int); // 0x00000001404017C0
// Non-original partial modern areaeffect descriptor preserves the actual source flag/unit/skill/coordinates/level/callback roles; all unrelated options zero.
struct Effect{unsigned flags,pad4;Unit*unit;int skill,x,y,option1,level,option2,option3,option4;Callback callback;};
void Apply(Game*,Effect*); // 0x00000001403B55B0
// Actual source-known SKILLS area-effect dispatcher, modern descriptor ABI, no network implementation.
inline void At(Game*g,unsigned flags,int x,int y,Unit*u,int skill,int level,Callback callback){Effect p={};p.flags=flags;p.x=x;p.y=y;p.unit=u;p.skill=skill;p.level=level;p.callback=callback;Apply(g,&p);}
// Whole primaryMissMode5757/005B0940 +fullsupported454B00; exact table19RadamentDeath. Source-known descriptor construction wraps old eightargument gameplay helper.
// 0x00000001404017F0
int MISSMODE_SrvDo19_RadamentDeath(Game*g,Unit*u){int frame=Frames(u);if(frame>1&&frame<25)At(g,0x3002,X(u),Y(u),u,124,1,Area);else if(frame==1)At(g,0x3002,X(u),Y(u),u,124,1,First);return sub_00000001403F17D0(g,u);}
