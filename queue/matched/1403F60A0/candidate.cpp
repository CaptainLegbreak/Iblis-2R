#include "D2Assert.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" float ceilf(float); // 0x00000001415A72F8
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x40];unsigned flags;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0x1C];short overlay;char pad5A[2];int param[5];char pad70[0x4C];unsigned rangeCalc;char padC0[0x10C];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x000000014006CD90
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Dead(Unit*u){if(!u)return 1;int flag=0;if(u)flag=(u->flags>>16)&1;if(flag)return 1;switch(LoadB(u->type)){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
inline unsigned Random(Seed*s){unsigned long long value=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return(unsigned)value;}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned roll=Random(s);if(max&(max-1))return roll%(unsigned)max;return roll&(max-1);}
struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0x2C];};
Unit* Create(Game*,D2MissileStrc*); // 0x0000000140407790
// iblis: differs actualsourceknown gameplay gamepointer; full parameterrecord pointer API.
StatRecord* Cost(unsigned char,int); // 0x00000001400F94C0
// iblis: differs canonical statsrecord pointer physicalview shared by actualGetTotal, no ABIchange.
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int MaxLife(Unit*); // 0x0000000140256210
int MaxMana(Unit*); // 0x0000000140256270
void SetUnitStat(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actualsubmitted254410 definition proves ushortlayer; full layerzero retained.
void UNITS_SetOverlay(Unit*,int); // 0x0000000140281300
// iblis: differs the call passes two arguments; the third is never set here
// Actualcurrenttwoformaloverlay operation, no fabricatedunusedthirdslot.
struct Tables{char pad[0x1268];int overlayCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs only the overlay count of the tables is laid out here
// Actual source-known overlaycount accessor force-inlined where retail expands its assert/tablebody; no alternatecallee logic.
__forceinline int OverlayCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->overlayCount;}
inline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=Cost(u->version,stat);if(!row)return 0;return GetTotal(list,stat<<16,row);}
__forceinline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if((value>>4)<divisor)return(int)((long long)multiplier*value/divisor);return(int)((unsigned)multiplier*(unsigned)(value/divisor));}if(multiplier>0x10000){if((multiplier>>4)<divisor)return(int)((long long)multiplier*value/divisor);return(int)((unsigned)value*(unsigned)(multiplier/divisor));}return(int)((unsigned)multiplier*(unsigned)value)/divisor;}
// WholeprimaryMissMode5228/005AFD70 andfullsupported45A990; anchoredtable29. D2R adds analogousmana branch andactualversionedrecord/overlaycount. Complete actual ratio source preserved.
// 0x00000001403F60A0
int MISSMODE_SrvDo29_RecyclerDelay(Game*g,Unit*u){const auto* row=sub_00000001400DD730(g->version,(int)ClassId(u));if(!row)return 2;int skill=SkillId(u);auto record=(const Skill*)GetSkill(g->version,skill);if(!record)return 2;auto owner=Owner(g,u);if(!owner||Dead(owner))return sub_00000001403F17D0(g,u);int level=Level(u);if(Elapsed(u)==row->param[0]){const int lifePercent=Evaluate(g->version,owner,record->calc[0],skill,level);if(lifePercent>0){int life=Stat(owner,6)>>8;int max=MaxLife(owner)>>8;if(life<max){life+=Ratio(max,lifePercent,100);SetUnitStat(owner,6,(life<max?life:max)<<8,0);if(row->overlay>0&&row->overlay<OverlayCount(g->version))UNITS_SetOverlay(owner,row->overlay);}}const int manaPercent=Evaluate(g->version,owner,record->calc[1],skill,level);if(manaPercent>0){int mana=Stat(owner,8)>>8;int max=MaxMana(owner)>>8;if(mana<max){mana+=Ratio(max,manaPercent,100);SetUnitStat(owner,8,(mana<max?mana:max)<<8,0);if(row->overlay>0&&row->overlay<OverlayCount(g->version))UNITS_SetOverlay(owner,row->overlay);}}}return sub_00000001403F17D0(g,u);}
