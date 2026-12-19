#include "D2Assert.h"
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
inline int Level(Unit*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int Frames(const Unit*u){if(!u||u->type!=3)return 0;const auto* data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline Path* GetPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int ReadStep(int*p){if(!p)return 0;return*p;}
inline int Step(Unit*u){if(u&&u->type==3&&u->data)return ReadStep(&u->data->step);return 0;}
// Non-original partial modern direction-value pointer view; same ordinary inherited step member proven by fullsupported458360.
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs actual ordinary game/unit typedpointer result with full3formals.
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
void CreateCollision(Game*,Unit*,int,int,int,int); // 0x00000001403F2790
int MissileFormula(unsigned char,Unit*,Unit*,unsigned,int,int); // 0x00000001402C1B20
// Full source-proven modern version/missile/owner/calc/id/level API, source unpaired459700.
void sub_00000001403F3F50(Game*,Unit*,int); // 0x00000001403F3F50
// iblis: differs equivalent source-known gameplay game/unit pointers, existing complete3formals.
// Actual verified93847 inline3BC110 nullable member-address guard retained (obsolete file asserts omitted onlywhere absent retail).
inline unsigned char Trigger(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=(unsigned char*)&data->step;if(field)return*field;}}return 0;}
// WholeprimaryMissMode4883/005AF240 +fullsupported459700, exact table17. Current rangeformula/source snapshots are retained, no protected bodies.
// 0x00000001403F4080
int MISSMODE_SrvDo17_CairnStones(Game*g,Unit*u){auto record=sub_00000001400DD730(g->version,(int)ClassId(u));if(!record)return 2;int remaining=Frames(u);int level=Level(u);int id=(int)ClassId(u);unsigned calc=record->rangeCalc;auto owner=Owner(g,u);int range=MissileFormula(g->version,u,owner,calc,id,level);if(record->sub>0&&remaining<range-record->param[0]&&remaining>record->param[0])CreateCollision(g,u,record->param[2],record->param[1],record->sub,5);if(record->param[3]>=0&&!Trigger(u)&&remaining<=record->param[4]+record->param[0])sub_00000001403F3F50(g,u,record->param[3]);return sub_00000001403F17D0(g,u);}
