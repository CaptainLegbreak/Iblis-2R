#include "D2Assert.h"
struct Event_140333C10 {unsigned char type;char p1[3];int frame;char p8[0x30];Event_140333C10* next;};
struct Stats_140333C10 {char p0[0x1c];int flags;char p20[0xb14];unsigned state54;};
struct Path_140333C10 {char p0[0x48];unsigned char flags;};
struct Unit_140333C10 {int type;char p4[8];int mode;char p10[0x28];Path_140333C10* path;char p40[0x48];Stats_140333C10* stats;char p90[0xb8];Event_140333C10* events;char p150[0x6d];unsigned char version;};
struct Game_140333C10 {char p0[0x170];int frame;};
struct D2DataTablesStrc;struct Slot_140333C10 {D2DataTablesStrc* tables;void* other;};
extern Slot_140333C10 g_aDataTables[4]; // 0x0000000141D259C0
struct Tables_140333C10 {char p0[0x2d0];int stateCount;};
inline void CheckState_140333C10(Unit_140333C10* u){if(u)switch(u->type){case 0:case 1:case 3:{auto version=u->version;D2_ASSERT(version>=1&&version<=3);auto tables=(Tables_140333C10*)g_aDataTables[version].tables;if(tables->stateCount>54){auto stats=u->stats;if(stats&&stats->flags<0)D2_ASSERT(!(stats->state54&0x400000));}break;}default:break;}}
inline int FirstFrame_140333C10(Unit_140333C10* u){int frame=0;if(u)for(auto e=u->events;e;){auto next=e->next;if(e->type==1&&e->frame>0&&(e->frame<frame||!frame))frame=e->frame;e=next;}return frame;}
// 0x0000000140333C10
int sub_0000000140333C10(Game_140333C10* game,Unit_140333C10* unit,int type,bool active){
 CheckState_140333C10(unit);
 switch(type){case 0:case 17:return 0;case 9:case 19:return 1;
 case 4:if(!unit||unit->mode!=19)return 1;D2_ASSERT(unit->type!=5);if(unit->path->flags&0x20)return 1;return 0;
 case 2:case 3:case 6:if(active)return 0;if(unit){if(unit->mode==19)return 1;}if(FirstFrame_140333C10(unit)-game->frame<=1)return 0;return 4;
 default:if(active)return 0;if(unit){if(unit->mode==19)return 1;}if(FirstFrame_140333C10(unit)-game->frame<=1)return 0;return 1;}
}
