#include "D2Assert.h"
// Full MonsterUnique.cpp2192 BugLightning, current cooldown/cast-ID/initialization-selector representation.
struct Monster{char unknown[0x1a];unsigned short typeFlags;int lastFrame;};
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char unknown[0x10];int x,y;};
struct StatList;struct StatRecord;
struct Unit{int type,classId,id,mode;Monster*monster;char gap18[0x10];unsigned seedLow,seedHigh;char gap30[8];union{Path*path;StaticPath*staticPath;};char gap40[0x48];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Game{char gap0[0x106];unsigned char version;char gap107[0x65];int castId,frame;};
struct Record_1400DD5D0{char bytes[0x144];};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
inline Monster* Mon(Unit*u){if(u&&u->type==1)return u->monster;return nullptr;}
inline int Level(Unit*u){if(u){auto stats=u->stats;if(stats){auto record=sub_00000001400DD5D0(u->version,12);if(record)return GetTotal(stats,0xc0000,reinterpret_cast<StatRecord*>(record));}}return 0;}

struct ModRow{char unknown[0x1c];int constant;};
struct Tables{char unknown[0x1468];ModRow*mods;unsigned long long count;};struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
struct SkillRecord{char unknown[0x84];int auraRange;};
SkillRecord* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs same actual skill-record pointer, exposing the source-proved auraRange84 member.
int sub_000000014028D240(unsigned char,Unit*,int,int,int); // 0x000000014028D240
// iblis: differs same physical Unit pointer passed as the source formula owner, all five arguments retained.
int sub_0000000140368A20(Game*,Unit*,int*,int*); // 0x0000000140368A20
// iblis: differs same physical game/unit pointers with source-known target-coordinate outputs.
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs identical physical unit prefix, canonical room result and one input retained.
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
struct FindArg{int flags;char alignment[4];Unit*unit;char unknown10[16];int x,y,range;char unknown2c[44];};
struct FindData{Unit**units;unsigned long long count;long long capacity;D2ActiveRoomStrc*room;void*unknown20;FindArg*arg;unsigned long long unknown30;int flags,x,y,range;};
void sub_0000000140295F50(unsigned char,FindData*); // 0x0000000140295F50
void sub_00000001403DB1A0(Game*,Unit*,Unit*,int); // 0x00000001403DB1A0
struct Allocator;struct VTable{void*slots[4];void(*Free)(Allocator*,void*);};struct Allocator{VTable*vtable;};
Allocator* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// iblis: differs canonical allocator pointer physical Free slot20, identical actual noarg accessor.
// Full primary MonsterUnique1723 + Skills3335 curse query/iteration; retail configuration selects chance.
// 0x00000001403DB3E0
void sub_00000001403DB3E0(Game*g,Unit*u,int mod,int unique){
 auto monster=Mon(u);if(monster&&(monster->typeFlags&0x410))return;
 int index=34;monster=Mon(u);if(monster)index|=(monster->typeFlags>>11)&1;
 D2_ASSERT(static_cast<unsigned char>(g->version-1)<=2);
 auto table=g_aDataTables[g->version].tables;int chance=0;
 if(index<(int)table->count&&(unsigned long long)index<table->count){auto row=table->mods+index;if(row)chance=row->constant;}
 if(!u)return;
 unsigned long long seed=(unsigned long long)u->seedLow*0x6ac690c5+u->seedHigh;u->seedLow=(unsigned)seed;u->seedHigh=(unsigned)(seed>>32);
 if((int)(u->seedLow%100)>=chance)return;
 int level=Level(u)/5+1;level=level<1?1:level;
 auto record=sub_0000000140067390(g->version,66);if(!record)return;
 int range=sub_000000014028D240(g->version,u,record->auraRange,66,level);range=range>1?range:1;range=range<40?range:40;
 int x,y;if(!sub_0000000140368A20(g,u,&x,&y))return;
 FindArg arg={};arg.flags=3;arg.unit=u;arg.x=x;arg.y=y;arg.range=range;
 auto room=sub_0000000140255D60(UNITS_GetRoom(u),x,y);if(!room)return;
 FindData data={};data.room=room;data.arg=&arg;data.x=x;data.y=y;data.range=range;
 sub_0000000140295F50(g->version,&data);
 auto first=data.units;for(auto at=first,end=first+data.count;at!=end;++at)sub_00000001403DB1A0(g,u,*at,level);
 if(data.capacity>=0){auto a=sub_0000000140B3AC60();a->vtable->Free(a,first);}
}
