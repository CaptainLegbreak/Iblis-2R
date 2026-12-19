#include "D2Assert.h"
struct Unit;struct StatList;struct Game{char gap[0x106];unsigned char version;};
struct Op{Game*game;Unit*object;Unit*player;};
struct Record{unsigned char code;char pad[3];int arg0,arg1,duration;};
struct Entry{int state;char gap[12];};
extern Entry g_ShrineTable[]; // 0x000000014164D80C
// iblis: differs same16-byte state-column view; state at0 and remaining12 bytes are the other rows columns, identical to existing TableEntry_1403EACC0.
struct Curse{Unit*unit;Unit*target;int skill,level,duration,stat,value,state;void(*remove)(void*,Unit*);};
StatList* ApplyState(Curse*); // 0x00000001403AEF40
// iblis: differs full same48-byte curse physical entry, opaque ordinary state-effect application.
int Calculate(unsigned char,int,int,int,Unit*); // 0x00000001403EA520
// Actual supported unpaired140594DA0.cpp proves dataset,unusedint,stat,value,unit. Current source-known body corroborates all four consumed slots.
__forceinline StatList* ApplyShrine(Unit*u,Unit*t,int duration,int value,int stat,int state,void(*callback)(void*,Unit*)){Curse c={};c.unit=u;c.skill=0;c.level=0;c.target=t;c.duration=duration;c.stat=stat;c.value=value;c.state=state;c.remove=callback;return ApplyState(&c);}

int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
// Complete primary ObjMode3521. Supported93847 actual five-slot Calculate contract; incoming Op low32bits is labelled physical ignored-slot carrier only.
// 0x00000001403EA8D0
void D2GAME_SHRINES_CombatBoost(unsigned char version,Op*op,Record*r){D2_ASSERT(r->code<24);unsigned index=r->code;int value=Calculate(version,(int)(unsigned long long)op,19,r->arg0,op->player);StatList*s=ApplyShrine(op->object,op->player,r->duration,r->arg1,25,g_ShrineTable[index].state,nullptr);STATLIST_SetStatValue(op->game->version,s,19,value,0);}


