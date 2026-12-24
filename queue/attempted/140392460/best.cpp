#include "D2Assert.h"
struct Unit;struct StatList;struct Game{char gap[0x106];unsigned char version;};
struct Op{Game*game;Unit*object;Unit*player;};
struct Record{unsigned char code;char pad[3];int arg0,arg1,duration;};
struct Entry{void*callback;int stat,state;};
extern Entry g_ShrineTable[]; // 0x00000001415737F0

struct Curse{Unit*unit;Unit*target;int skill,level,duration,stat,value,state;void(*remove)(void*,Unit*);};
StatList* ApplyState(Curse*); // 0x0000000140363230
// iblis: differs full same48-byte curse physical entry, opaque ordinary state-effect application.
int Calculate(unsigned char,int,int,int,Unit*); // 0x0000000140391F80
// Actual supported unpaired140594DA0.cpp proves dataset,unusedint,stat,value,unit. Current source-known body corroborates all four consumed slots.
__forceinline StatList* ApplyShrine(Unit*u,Unit*t,int duration,int value,int stat,int state,void(*callback)(void*,Unit*)){Curse c={};c.unit=u;c.skill=0;c.level=0;c.target=t;c.duration=duration;c.stat=stat;c.value=value;c.state=state;c.remove=callback;return ApplyState(&c);}

#include <cstring>
struct Stat {unsigned packed;int value;};
struct StatArray {Stat* data;unsigned long long size;};
struct StatList {char pad00[8];int ownerType;char pad0C[0x10];int flags;char pad20[0x10];StatArray stats;};
Stat* sub_000000014020B870(StatArray*,unsigned); // 0x000000014020B870
Stat* sub_000000014020B8F0(StatArray*,unsigned); // 0x000000014020B8F0
void sub_000000014020D0C0(unsigned char,StatList*,unsigned,int,void*); // 0x000000014020D0C0
void sub_000000014020BA40(unsigned char,StatList*,int); // 0x000000014020BA40
inline void ShiftStats(Stat* first,Stat* last,Stat* destination){memcpy(destination,first,(last-first)*sizeof(Stat));}
inline void Remove(StatArray* a,Stat* p){auto index=p-a->data;auto at=a->data+index;ShiftStats(at+1,a->data+a->size,at);--a->size;}
// STATLIST_SetBaseStat-like retail setter, sharing verified range-erasure helpers.
// Existing exact real setter body, ordinary inline permits constant-stat specialization.
inline int STATLIST_SetStatValue(unsigned char version,StatList* p,int stat,int value,unsigned short layer){if(!p)return 0;unsigned packed=(stat<<16)+layer;auto found=sub_000000014020B870(&p->stats,packed);if(!found){if(!value)return 0;found=sub_000000014020B8F0(&p->stats,packed);}int delta=value-found->value;if(!delta)return 0;if(!value)Remove(&p->stats,found);else found->value=value;sub_000000014020D0C0(version,p,packed,delta,nullptr);if(p->flags<0&&p->ownerType==0)sub_000000014020BA40(version,p,packed);return 1;}

int MaxStamina(Unit*); // 0x000000014020FB10
void SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
void RemoveStamina(void*,Unit*); // 0x0000000140392430
// Complete primary ObjMode3558; modern existing real setter inline body supports constant specialization.
// 0x0000000140392460
void D2GAME_SHRINES_Stamina(unsigned char version,Op*op,Record*r){D2_ASSERT(r->code<24);unsigned index=r->code;int max=MaxStamina(op->player);SetUnitStat(op->player,10,max,0);int value=Calculate(version,(int)(unsigned long long)op,g_ShrineTable[index].stat,r->arg0,op->player);StatList*s=ApplyShrine(op->object,op->player,r->duration,value,g_ShrineTable[index].stat,g_ShrineTable[index].state,RemoveStamina);STATLIST_SetStatValue(op->game->version,s,10,2*value,0);STATLIST_SetStatValue(op->game->version,s,28,1000,0);}
