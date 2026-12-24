#include "D2Assert.h"
#include <cstdlib>
// Complete MonsterMode.cpp1262..1364; modern state-tail and tagged callback contracts from full known callers.
struct StatRecord;struct StateRecord{char p0[0x12];unsigned char flags;};
struct StatList{char p0[8];int ownerType,ownerId;char p10[0xc];int flags;};
struct Event{unsigned char type;char p1[0x37];Event*next;};
struct Unit{int type,cls,id,mode;char p10[0x78];StatList*stats;char p90[0x80];int lastHit;char p114[0x14];unsigned flagsEx;char p12c[0x1c];Event*events;char p150[0x6d];unsigned char version;};
struct Game{char p0[0x170];unsigned frame;};
struct Tables{char p0[0x2d0];int stateCount;char p2d4[0x134];unsigned*lifeMask;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
StatRecord*FindRecord(unsigned char,int); // 0x00000001400DD5D0
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
int Base(StatList*,int,StatRecord*); // 0x000000014020BB00
int CheckMask(Unit*,unsigned*); // 0x0000000140255A00
void Schedule(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
void RemoveEvent(Game*,Event*); // 0x00000001402EB5B0
int MaxHP(Unit*); // 0x000000014020FA50
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
unsigned char HPPercent(Unit*); // 0x00000001403388A0
void QueueLife(Unit*,unsigned char); // 0x000000014036EE70
StatList*StateList(Unit*,int); // 0x000000014020EC20
Unit*ServerUnit(Game*,int,int); // 0x000000014032BC80
StateRecord*StateRow(unsigned char,int); // 0x0000000140180910
void Refresh(Unit*); // 0x0000000140262540
void Kill(Game*,Unit*,Unit*,int); // 0x000000014034E540
struct Level{char p0[0x1f8];int id;};struct DrlgRoom{char p0[0x90];Level*level;};struct Room{char p0[0x18];DrlgRoom*room;};
Room*GetRoom(Unit*); // 0x0000000140237CA0
struct Tagged14005F1C0;void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct DamageCallbackObject{virtual ~DamageCallbackObject();};
struct DamageCallbackStorage{union{unsigned char aInlineData[40];unsigned long long tag;};__forceinline DamageCallbackStorage():aInlineData{}{tag=1;}__forceinline DamageCallbackObject*GetObject(){if(tag&1)return reinterpret_cast<DamageCallbackObject*>(tag&~1ull);return reinterpret_cast<DamageCallbackObject*>(this);}__forceinline ~DamageCallbackStorage(){if(auto p=GetObject()){p->~DamageCallbackObject();sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));}}};
void Trigger(Game*,int,Unit*,Unit*,void*,DamageCallbackStorage*); // 0x000000014037E0C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline int Stat(Unit*u,int id){D2_ASSERT(u);auto s=u->stats;if(!s)return 0;auto r=FindRecord(u->version,id);if(!r)return 0;return Total(s,id<<16,r);}
__forceinline int BaseStat(Unit*u,int id){auto r=FindRecord(u->version,id);if(!r)return 0;auto s=u->stats;if(!s)return 0;return Base(s,id<<16,r);}
__forceinline unsigned*Bits(StatList*s){return reinterpret_cast<unsigned*>(reinterpret_cast<unsigned char*>(s)+0xb30);}
__forceinline bool HasState(Unit*u,int id){if(u->type!=0&&u->type!=1&&u->type!=3)return false;auto t=GetTables(u->version);if(id>=t->stateCount)return false;auto s=u->stats;return s&&s->flags<0&&(Bits(s)[(unsigned long long)id>>5]&(1u<<(id&31)));}
__forceinline void Enable(Unit*u,int id){if(id<GetTables(u->version)->stateCount){auto s=u->stats;if(s&&s->flags<0&&id<511){unsigned long long index=(unsigned long long)id>>5;unsigned mask=1u<<(id&31);unsigned old=Bits(s)[index];Bits(s)[index]=old|mask;if(!(old&mask)){auto v=u->version;unsigned long long offset=(GetTables(v)->stateCount+31)/32;Bits(s)[index+offset]|=mask;auto r=StateRow(v,id);if(r&&(r->flags&2))u->flagsEx|=8;}}Refresh(u);}}
__forceinline void Delete(Game*g,Unit*u){for(auto e=u->events;e;){auto next=e->next;if(e->type==3)RemoveEvent(g,e);e=next;}}
__forceinline bool Town(Room*r){switch(r->room->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// 0x0000000140388920
void MONSTERMODE_ApplyStatRegen(Game*g,Unit*u,int eventType,int param){int regen=Stat(u,74);if(CheckMask(u,GetTables(u->version)->lifeMask))regen-=BaseStat(u,74);if(HasState(u,52)&&regen>=0)return;Schedule(g,u,3,g->frame+1,nullptr,0,0,0);if(!regen){Delete(g,u);return;}int hp=Stat(u,6);int max=MaxHP(u);if(regen<0&&hp<256){auto room=GetRoom(u);if(!room||Town(room))return;}hp+=regen;if(hp>max){Delete(g,u);hp=max;}if(hp<1)hp=0;SetStat(u,6,hp,0);unsigned char old=(unsigned char)Stat(u,352);unsigned char percent=HPPercent(u);if(abs(int(old)-int(percent))>4){QueueLife(u,percent);SetStat(u,352,percent,0);}if(hp||!u||!u->mode||u->mode==12)return;StatList*list=0;int states[2]={2,62};for(int i=0;i<2;++i){if(list)break;list=StateList(u,states[i]);}u->lastHit=0;Unit*killer=0;if(list)killer=ServerUnit(g,list->ownerType,list->ownerId);if(HasState(u,54)){Enable(u,92);return;}Kill(g,u,killer,1);{DamageCallbackStorage callback;Trigger(g,10,u,killer,0,&callback);}if(killer){DamageCallbackStorage callback;Trigger(g,9,killer,u,0,&callback);}}
