#include "D2Assert.h"
struct Unit;struct StatList;struct Game;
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
// Complete primary ObjMode3500. Non-original physical unused-slot carrier retains incoming Op low32bits in the source-proved ignoredint; no original meaning asserted.
// 0x0000000140392600
void D2GAME_SHRINES_DefensiveBoost(unsigned char version,Op*op,Record*r){D2_ASSERT(r->code<24);unsigned index=r->code;int stat=g_ShrineTable[index].stat;int value=0;if(stat!=-1){value=Calculate(version,(int)(unsigned long long)op,stat,r->arg0,op->player);stat=g_ShrineTable[index].stat;}ApplyShrine(op->object,op->player,r->duration,value,stat,g_ShrineTable[index].state,nullptr);}


