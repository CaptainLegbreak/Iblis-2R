#include "D2Assert.h"
// Complete primary ObjMode1541..1576 shrine health/mana; source-anchored24tableD800. Current dispatch datasetbyte first is retained even unused.
struct StatList;struct StatRecord;struct Unit{int type;char gap4[0x84];StatList*stats;char gap90[0x12d];unsigned char tableIndex;};struct Op{void*game;Unit*object;Unit*player;};struct ShrineRecord;
StatRecord* GetRecord(unsigned char,int); // 0x00000001400F94C0
// iblis: differs same opaque ItemStatCost144B record pointer.
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int MaxLife(Unit*); // 0x0000000140256210
int MaxMana(Unit*); // 0x0000000140256270
void AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254130
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
struct StatIncrease{Unit*unit;int stat,delta;};
void Notify(char*,const StatIncrease*); // 0x00000001400780C0
// iblis: differs same 16B source-known positive-stat event as exact254410; canonical bool* refers to other payloads.
inline int Value(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=GetRecord(u->tableIndex,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,record);}
// Modern StatIncrease notification independently established by exact254410 + current wrappers; opaque event runtime remains unmodified.
inline void AddUnit(Unit*u,int stat,int delta,unsigned short layer){if(delta){D2_ASSERT(u);AddStat(u->tableIndex,u->stats,stat,delta,layer);if(delta>0){StatIncrease event={u,stat,delta};Notify(((char*)Events())+0x5c8,&event);}}}
// 0x1403E86F0
void D2GAME_SHRINES_Refill(unsigned char dataset,Op*op,ShrineRecord*record){int hp=MaxLife(op->player)-Value(op->player,6,0);if(hp)AddUnit(op->player,6,hp,0);int mana=MaxMana(op->player)-Value(op->player,8,0);if(mana)AddUnit(op->player,8,mana,0);}
