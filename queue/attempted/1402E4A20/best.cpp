#include "D2Assert.h"
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memset(void*,int,unsigned long long);
extern "C" void* memcpy(void*,const void*,unsigned long long);
struct Game;struct StatList;struct StatRow;
struct Seed{unsigned low,high;};
struct ItemData{int quality;Seed seed;char pC[4];unsigned startSeed;char p14[4];unsigned flags;char p1C[0x18];int fileIndex;int level;char p3C[4];unsigned short format;char p42[0x1B];unsigned char earLevel;char p5E;char name[61];};
struct Path{unsigned short p0,x,p4,y;char p8[8];int staticX,staticY;};
struct D2UnitStrc{int type,cls,id,mode;ItemData*data;char p18[0x10];Seed seed;char p30[8];Path*path;char p40[0x48];StatList*stats;char p90[0x12D];unsigned char version;};
struct ItemRow{char p0[0x142];unsigned char stackable;};
struct Drop{D2UnitStrc*unit;Seed*seed;Game*game;int level;int unused1C;int id,spawn,x,y;char p30[8];unsigned short initFlags,format;int force,quality,quantity,minDur,maxDur,itemIndex;unsigned flags,initialSeed,itemSeed;unsigned char earLevel;char p61[7];char name[61];char pA5[0x23];};
static_assert(sizeof(Drop)==0xC8,"modern item descriptor");
unsigned short sub_000000014022EFB0(D2UnitStrc*); // 0x000000014022EFB0
int sub_0000000140227820(D2UnitStrc*); // 0x0000000140227820
ItemRow*sub_0000000140214DE0(unsigned char,int); // 0x0000000140214DE0
StatRow*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,unsigned,StatRow*); // 0x000000014020BB70
int sub_000000014020BB00(StatList*,unsigned,StatRow*); // 0x000000014020BB00
int sub_000000014027D780(D2UnitStrc*); // 0x000000014027D780
int ITEMS_GetFileIndex(D2UnitStrc*); // 0x000000014022CEE0
inline ItemData*Data(D2UnitStrc*u){if(u&&u->type==4)return u->data;return nullptr;}
inline int Level(D2UnitStrc*u){auto data=Data(u);if(data){if(data->level<1)data->level=1;return data->level;}return 1;}
inline int Quality(D2UnitStrc*u){auto data=Data(u);if(data)return data->quality;return 2;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:{auto path=u->path;if(path)return path->x;return 0;}}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:{auto path=u->path;if(path)return path->y;return 0;}}}
inline int Stat(D2UnitStrc*u,int id){auto list=u->stats;if(!list)return 0;auto row=sub_00000001400DD5D0(u->version,id);if(!row)return 0;return sub_000000014020BB70(list,(unsigned)id<<16,row);}
inline int Base(D2UnitStrc*u,int id){auto row=sub_00000001400DD5D0(u->version,id);if(!row)return 0;auto list=u->stats;if(!list)return 0;return sub_000000014020BB00(list,(unsigned)id<<16,row);}
inline bool Stackable(D2UnitStrc*u){if(u->type!=4)return false;auto row=sub_0000000140214DE0(u->version,u->cls);D2_ASSERT(row);return row->stackable!=0;}
inline int File(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==4);D2_ASSERT(u->data);return u->data->fileIndex;}
inline unsigned Flags(D2UnitStrc*u){auto data=Data(u);if(data)return data->flags;return 0;}
inline unsigned StartSeed(D2UnitStrc*u){auto data=Data(u);if(data)return data->startSeed;return 0;}
inline const char*Name(D2UnitStrc*u){auto data=Data(u);if(data)return data->name;return nullptr;}
inline unsigned char EarLevel(D2UnitStrc*u){auto data=Data(u);if(data)return data->earLevel;return 1;}
inline void CopyName(char*dest,const char*source){unsigned long long count=strlen(source);const unsigned long long limit=60;unsigned long long length=count<limit?count:limit;memcpy(dest,source,length);dest[length]=0;}
// Complete Items.cpp1951 FillItemDrop with actual C8 descriptor and observed bounded60-byte name copy. All APIs opaque; no packet implementation.
// 0x00000001402E4A20
void sub_00000001402E4A20(Game*game,Drop*drop,D2UnitStrc*item){memset(drop,0,sizeof(*drop));drop->game=game;drop->format=sub_000000014022EFB0(item);drop->level=Level(item);if(drop->level<=0)drop->level=1;drop->id=item?item->cls:-1;drop->spawn=item?item->mode:0;drop->quality=Quality(item);drop->x=X(item);drop->y=Y(item);
 if(sub_0000000140227820(item)==4)drop->quantity=Stat(item,14);else if(Stackable(item)){int quantity=Stat(item,70);D2_ASSERT(quantity>=0);drop->quantity=quantity;}
 drop->seed=&item->seed;drop->initFlags=1;drop->initialSeed=(unsigned)sub_000000014027D780(item);drop->itemSeed=StartSeed(item);drop->itemIndex=File(item);drop->flags=Flags(item);drop->minDur=Stat(item,72);drop->maxDur=Base(item,73);drop->itemIndex=ITEMS_GetFileIndex(item);drop->force=0;
 if(sub_0000000140227820(item)==7){CopyName(drop->name,Name(item));drop->earLevel=EarLevel(item);}else if(Flags(item)&0x1000000){CopyName(drop->name,Name(item));}
}
