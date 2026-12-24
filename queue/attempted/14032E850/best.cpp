#include "D2Assert.h"
// Full supported unpaired14048E600.cpp +primarySUnit2558/1562, MonsterRegion552.
struct Unit;struct Room{char gap[0x44];int allied;};
struct Region{char gap[0x2D8];int count;char gap2DC[8];unsigned char quest;};
struct Game{char gap[0x1D0];Region*regions[1024];};
struct MonsterData{char gap[0x30];unsigned char flags;char gap31[0x43];int level;};
struct List{char gap[0x1C];unsigned flags;int state;char gap24[0x44];List*next;};
struct Stats:List{char gap70[0x60];List*first;List*second;char gapE0[0xA50];unsigned bits[1];};
struct Unit{unsigned type;int classId;unsigned id;int mode;MonsterData*data;char gap18[0x70];Stats*stats;char gap90[0x48];Game*game;char gapE0[0x44];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct Bank{char gap[0x2D0];int stateCount;};struct BankSlot{Bank*bank;void*unused;};
extern BankSlot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs partial view of same actual slot/count at2D0.
struct StatRecord;
struct StateRecord{char gap[0x12];unsigned char flags;};
StatRecord* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
StateRecord* sub_0000000140180910(unsigned char,int); // 0x0000000140180910
int sub_000000014020BB00(List*,int,StatRecord*); // 0x000000014020BB00
List* sub_000000014020D7D0(int,int,int,unsigned); // 0x000000014020D7D0
void sub_000000014020DFF0(Unit*,List*,int); // 0x000000014020DFF0
int STATLIST_SetStatValue(unsigned char,List*,int,int,unsigned short); // 0x000000014020E3E0
void sub_0000000140255720(Unit*,int); // 0x0000000140255720
void sub_0000000140262540(Unit*); // 0x0000000140262540
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
void sub_0000000140224BB0(Unit*); // 0x0000000140224BB0
// iblis: differs complete source caller Unit/List views, all actual physical signatures retained.
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].bank->stateCount;}
inline List* FindList(Unit*u,int state){
 if(!u)return nullptr;Stats*s=u->stats;if(!s||!(s->flags&0x80000000u))return nullptr;
 for(List*l=s->first;l;l=l->next)if(l->state==state)return l;
 for(List*l=s->second;l;l=l->next)if(l->state==state)return l;
 return nullptr;
}
// Items7290 and StatsEx ToggleState full constant-state expansion, actual high/low state mask arrays.
// non-original: specialize only the actual set=true caller of the complete state operation.
inline void ToggleStateOn(Unit*u,int state){
 if(state>=0&&state<StateCount(u->version)){
  Stats*s=u->stats;
  if(s&&(s->flags&0x80000000u)){
   auto bits=reinterpret_cast<unsigned*>(reinterpret_cast<char*>(s)+0xB30);
   unsigned bit=1u<<(state&31);unsigned old=bits[state>>5];bits[state>>5]=old|bit;
   if(!(old&bit)){
    bits[(state>>5)+(StateCount(u->version)+31)/32]|=bit;
    StateRecord*r=sub_0000000140180910(u->version,state);
    if(r&&(r->flags&2))u->flagsEx|=8;
   }
  }
  sub_0000000140262540(u);
 }
}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return 1;}}
inline int MonsterDead(Unit*u){return u&&u->type==1&&(u->mode==0||u->mode==12);}
inline int Summoner(Unit*u,int mask){if(u&&u->type==1&&u->data)return u->data->flags&mask;return 0;}
inline int Level(Unit*u){if(u&&u->type==1&&u->data)return u->data->level;return 0;}
inline void RegionUpdate(Region**regions,Unit*u,int oldAlign,int newAlign){
 if((u?u->type:6)==1&&!Dead(u)&&!Summoner(u,2)){
 Region*r=regions[Level(u)];
 if(r&&!r->quest&&oldAlign!=newAlign){if(oldAlign==0&&(newAlign==1||newAlign==2))--r->count;if(newAlign==0&&oldAlign!=4)++r->count;}
 }
}
inline void UpdateAlignment(Unit*u,int oldAlign,int newAlign,int update){
 if((u?u->type:6)!=1||!u->game)return;
 if(update)RegionUpdate(u->game->regions,u,oldAlign,newAlign);
 if(oldAlign==newAlign)return;
 Room*room=UNITS_GetRoom(u);
 if(room){if(newAlign==2)++room->allied;else if(oldAlign==2){D2_ASSERT(room->allied>0);--room->allied;}}
 if(!MonsterDead(u))sub_0000000140224BB0(u);
}
inline int TestFlag(Unit*u,unsigned mask){if(u)return (u->flags&mask)!=0;return 0;}
// 0x000000014032E850
void sub_000000014032E850(Unit*u,unsigned char alignment,int update){
 const int next=alignment;int previous=4;if(!u)return;D2_ASSERT(next<3);
 const int id=u->classId;
 if(id!=351&&id!=352&&id!=353&&next==0&&TestFlag(u,0x80000000u))return;
 List*list=FindList(u,105);
 if(!list){list=sub_000000014020D7D0(0,0,u->type,u->id);D2_ASSERT(list);list->state=105;sub_000000014020DFF0(u,list,1);ToggleStateOn(u,105);}
 else{StatRecord*r=sub_00000001400DD5D0(u->version,172);previous=r?sub_000000014020BB00(list,172<<16,r):0;}
 STATLIST_SetStatValue(u->version,list,172,next,0);
 sub_0000000140255720(u,105);
 UpdateAlignment(u,previous,next,update);
}
