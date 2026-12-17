#include "D2Assert.h"
struct Event_14037F490 {unsigned char type;char p1[3];int frame;char p8[0x30];Event_14037F490* next;};
struct Stats_14037F490 {char p0[0x1c];int flags;char p20[0xb14];unsigned state54;};
struct Path_14037F490 {char p0[0x48];unsigned char flags;};
struct Unit_14037F490 {int type;char p4[8];int mode;char p10[0x28];Path_14037F490* path;char p40[0x48];Stats_14037F490* stats;char p90[0xb8];Event_14037F490* events;char p150[0x6d];unsigned char version;};
struct Game_14037F490 {char p0[0x170];int frame;};
struct D2DataTablesStrc;struct Slot_14037F490 {D2DataTablesStrc* tables;void* other;};
extern Slot_14037F490 g_aDataTables[4]; // 0x0000000141E14C40
struct Tables_14037F490 {char p0[0x2d0];int stateCount;};
inline void CheckState_14037F490(Unit_14037F490* u){if(u)switch(u->type){case 0:case 1:case 3:{auto version=u->version;D2_ASSERT(version>=1&&version<=3);auto tables=(Tables_14037F490*)g_aDataTables[version].tables;if(tables->stateCount>54){auto stats=u->stats;if(stats&&stats->flags<0)D2_ASSERT(!(stats->state54&0x400000));}break;}default:break;}}
inline int FirstFrame_14037F490(Unit_14037F490* u){int frame=0;if(u)for(auto e=u->events;e;){auto next=e->next;if(e->type==1&&e->frame>0&&(e->frame<frame||!frame))frame=e->frame;e=next;}return frame;}
// 0x000000014037F490
int sub_000000014037F490(Game_14037F490* game,Unit_14037F490* unit,int type,bool active){
 CheckState_14037F490(unit);
 switch(type){case 0:case 17:return 0;case 9:case 19:return 1;
 case 4:if(!unit||unit->mode!=19)return 1;D2_ASSERT(unit->type!=5);if(unit->path->flags&0x20)return 1;return 0;
 case 2:case 3:case 6:if(active)return 0;if(unit){if(unit->mode==19)return 1;}if(FirstFrame_14037F490(unit)-game->frame<=1)return 0;return 4;
 default:if(active)return 0;if(unit){if(unit->mode==19)return 1;}if(FirstFrame_14037F490(unit)-game->frame<=1)return 0;return 1;}
}
