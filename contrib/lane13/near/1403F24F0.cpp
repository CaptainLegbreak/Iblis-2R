// iblis: std:c++17
#include "D2Assert.h"
extern "C" float sub_00000001415A72F8(float); // 0x00000001415A72F8
// Non-original source-symbol view uses the real current placeholder name and samefloat ABI/address to avoid compiler builtin purity assumptions; no body/clobber model.
// Known opaque ordinary runtime: matched401AE0 explicitly proves sub_00000001415A72F8 at thisVA; source FramesLeft3BB1E0 independently uses RoundUpFrame/40.
struct Game{char pad[0x106];unsigned char version;};struct Unit;struct Path{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;char pad4C[0x24];Unit*target;};struct Static{char pad[0x10];int x,y;};struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;};
struct Unit{int type,classId,id,mode;MissileData*data;char pad18[0x20];union{Path*path;Static*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x20];int param[5];char pad70[0x4C];unsigned rangeCalc;char padC0[0x10C];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs equivalent known ordinary game/unit pointers and actual collision result/fulltwoformals.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
// Non-original unsigned low32classId representation preserves nullUINT_MAX and conversion to real inttableindex.
inline int Level(Unit*u){auto data=(u&&u->type==3)?u->data:nullptr;if(!data)return 0;return data->level;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto* data=u->data;if(!data)return 0;return(int)sub_00000001415A72F8(data->milliseconds/40.0f);}return 0;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline Path* GetPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int ReadStep(int*p){if(!p)return 0;return*p;}
// Actual full verified93847 source3BC0A0 nested nullable member-field getter, retaining real source phase.
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
// Non-original partial modern direction-value pointer view; same ordinary inherited step member proven by fullsupported458360.
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs actual ordinary game/unit typedpointer result with full3formals.
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
struct LevelRecord{char pad[0x1F8];int id;};struct RoomEx{char pad[0x90];LevelRecord*level;};struct Room{char pad[0x18];RoomEx*room;};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs equivalent ordinary unit/room pointers, actualoneformal.
void Validate(Game*,Unit*); // 0x0000000140378760
int Hostile(Game*,Unit*,Unit*,bool); // 0x0000000140379B10
// Source-known ordinary hostility predicate; actualcurrentfourthbooltrue retained unlike earlier weak3formal source.
int Distance(Unit*,Unit*); // 0x00000001402CADB0
void Calculate(Path*,Unit*,int,int); // 0x000000014026B2A0
// Actual fullsupported458560 fourformal pathcompute, finalone retained.
inline int Dead(Unit*u){if(!u)return 1;int flag=0;if(u)flag=(u->flags>>16)&1;if(flag)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline bool Town(Room*r){if(!r)return false;switch(r->room->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
template<class P>inline auto PathTargetUnit(P*p)->decltype(p->target){return p?p->target:nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto t=PathTargetUnit(GetPath(u));if(t==u)return nullptr;return t;}
// WholeprimaryMissMode4501/005AE780 +fullsupported458560, exacttable7 GuidedArrow. Real known nullable target/death/roomtown/hostility/path bodies; sub_00000001415A72F8 opaque runtime established from matchedsource, not inspected.
// 0x00000001403F24F0
int MISSMODE_SrvDo07_GuidedArrow_BoneSpirit(Game*g,Unit*u){auto row=sub_00000001400DD730(g->version,(int)ClassId(u));if(!row)return 2;auto owner=Owner(g,u);if(!owner||Dead(owner)||Town(UNITS_GetRoom(u)))return 2;if(Step(u)&1){Validate(g,u);auto path=GetPath(u);auto target=Target(g,u);if(target&&(Dead(target)||!Hostile(g,owner,target,true)))target=nullptr;int param=row->param[0];if(param<=0)param=5;if(target&&!(Frames(u)%param)){int distance=Distance(u,target);if(distance>3&&distance<25)Calculate(path,u,0,1);}}return sub_00000001403F17D0(g,u);}
