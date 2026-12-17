#include "D2Assert.h"
struct Stats_14031A0A0 {char p0[0x1c];int flags;char p20[0xb10];unsigned words[7];};
struct Unit_14031A0A0 {int type;char p4[0x84];Stats_14031A0A0* stats;char p90[0x12d];unsigned char version;};
struct Game_14031A0A0 {char p0[0x106];unsigned char version;};
struct Record_14031A0A0 {int type,id;};
struct D2DataTablesStrc;struct Slot_14031A0A0 {D2DataTablesStrc* tables;void* other;};
extern Slot_14031A0A0 g_aDataTables[4]; // 0x0000000141E14C40
struct Tables_14031A0A0 {char p0[0x2d0];int stateCount;};
__forceinline bool State_14031A0A0(Unit_14031A0A0* unit,int state){if(!unit)return false;switch(unit->type){case 0:case 1:case 3:break;default:return false;}auto version=unit->version;D2_ASSERT(version>=1&&version<=3);if(((Tables_14031A0A0*)g_aDataTables[version].tables)->stateCount<=state)return false;auto stats=unit->stats;if(!stats||stats->flags>=0)return false;return(stats->words[(unsigned)state>>5]&(1u<<(state&31)))!=0;}
// 0x000000014031A0A0
bool sub_000000014031A0A0(Game_14031A0A0* game,Unit_14031A0A0* unit,bool first,Record_14031A0A0* record,bool second){
 if(unit&&unit->type==1){if(record->type!=1)return false;return game->version!=1;}
 if(State_14031A0A0(unit,209)){if(!second&&!first)return false;if(game->version<3)return false;return record->id==4;}
 if(State_14031A0A0(unit,186)){if(!second&&!first)return false;if(game->version==1)return false;return record->id==4;}
 int type=record->type;if(type==4||type==1)return true;if(State_14031A0A0(unit,7))return false;
 if(type==2)return true;int id=record->id;if(id==0||id==3)return true;if(id!=4)return false;return second||first;
}
