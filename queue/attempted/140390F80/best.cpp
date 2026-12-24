// Modern collected-unit array range traversal, same ordinary result-list iteration; no unit-find mutation during stat updates.
#include "D2Assert.h"
// Complete primary ObjMode1541..1576 shrine health/mana; source-anchored24tableD800. Current dispatch datasetbyte first is retained even unused.
struct StatList;struct StatRecord;struct Unit{int type,index,id;unsigned mode;char gap10[0x28];void*path;char gap40[0x48];StatList*stats;char gap90[0x94];unsigned flags,flagsEx,context;char gap130[0x8d];unsigned char tableIndex;};struct Game{char gap[0x16c];unsigned contextCounter;};struct Op{Game*game;Unit*object;Unit*player;};struct ShrineRecord{unsigned char code;char gap1[3];int arg0,arg1,duration;unsigned char reset;};
StatRecord* GetRecord(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs same opaque ItemStatCost144B record pointer.
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
int MaxLife(Unit*); // 0x000000014020FA50
int MaxMana(Unit*); // 0x000000014020FAB0
void AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E2F0
char* Events(); // 0x0000000140244490
struct StatIncrease{Unit*unit;int stat,delta;};
void Notify(char*,const StatIncrease*); // 0x000000014006E4A0
// iblis: differs same 16B source-known positive-stat event as exact254410; canonical bool* refers to other payloads.
inline int Value(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=GetRecord(u->tableIndex,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,record);}
// Modern StatIncrease notification independently established by exact254410 + current wrappers; opaque event runtime remains unmodified.
inline void AddUnit(Unit*u,int stat,int delta,unsigned short layer){if(delta){D2_ASSERT(u);AddStat(u->tableIndex,u->stats,stat,delta,layer);if(delta>0){StatIncrease event={u,stat,delta};Notify(Events()+0x5c8,&event);}}}

extern "C" void* memset(void*,int,unsigned long long);
struct Room;Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same real gameplay Unit/Room pointer prefixes.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x10);default:if(u->path)return *(unsigned short*)((char*)u->path+2);return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x14);default:if(u->path)return *(unsigned short*)((char*)u->path+6);return 0;}}
// SourceUnitFinds arg flags/coordinates, modern88B zero-init extent and livefield prefix.
struct FindArg{unsigned flags;int unknown4;Unit*unit;char unknown10[0x10];int x,y,size;char tail2C[0x2c];};
int Living(Unit*,void*); // 0x000000014038FE00
struct FindData{Unit**data;unsigned long long count;long long capacity;Room*room;int(*test)(Unit*,void*);FindArg*arg;int flags,x,y,size;};
void FindAll(unsigned char,FindData*); // 0x0000000140295F50
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
Allocator* GetAllocator(); // 0x0000000140B3AC60
// iblis: differs same canonical allocator virtualFree20 view.
struct MissileParams{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6c[4];unsigned initMode,initArg;char gap78[0x20];};
Unit* CreateMissile(Game*,MissileParams*); // 0x00000001403AEEA0
// iblis: differs same exact submitted3B4750 modern98B missile parameter prefix/API.
inline unsigned NextContext(Game*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
// 0x0000000140390F80
void D2GAME_SHRINES_Storm(unsigned char dataset,Op*op,ShrineRecord*record){auto room=UNITS_GetRoom(op->object);int x=X(op->object);int y=Y(op->object);FindArg arg;memset(&arg,0,sizeof(arg));arg.flags=0x583;arg.x=x;arg.y=y;arg.size=record->arg1;FindData data;data.data=nullptr;data.count=0;data.capacity=0;data.room=room;data.test=Living;data.arg=&arg;data.flags=0;data.x=x;data.y=y;data.size=record->arg1;FindAll(dataset,&data);for(auto cursor=data.data,end=data.data+data.count;cursor!=end;++cursor){auto unit=*cursor;if(unit&&(unit->type==1||unit->type==0)&&!Dead(unit)){int life=Value(unit,6,0)>>8;AddUnit(unit,6,((record->arg0*life)/-100)<<8,0);}}unsigned context=NextContext(op->game);for(int i=1;i<5;++i){for(int j=1;j<5;++j){MissileParams p;memset(&p,0,sizeof(p));p.flags=3;p.x=X(op->object);p.y=Y(op->object);p.targetX=(i&1)?5*i:-5*i;p.targetY=(j&1)?5*j:-5*j;p.owner=op->player;p.missileId=62;int level=Value(op->player,12,0)/5;if(level<1)level=1;else if(level>8)level=8;p.skillLevel=level;p.castId=context;CreateMissile(op->game,&p);}}if(data.capacity>=0)GetAllocator()->Free(data.data);}
