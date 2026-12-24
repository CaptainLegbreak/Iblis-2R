#include "D2Assert.h"
// Non-original minimal quest argument/event records, observed56-byte footprint and mutable signed callback index.
struct StatList;struct Quest;struct Link{Quest* quest;Link* next;};struct Unit{int type,classId;char p8[0x80];StatList* stats;char p90[0x30];Link* quests;char pc8[0xf5];unsigned char version;};struct Game{char p[0x104];unsigned char difficulty,unused,version;};struct Args{Game* game;int event,pad;Unit* target;Unit* source;unsigned long long p20,p28;void* p30;};using Callback=void(*)(Quest*,Args*);struct Quest{char p[0x12];unsigned char active;char p13[0x25d];Callback callbacks[16];};struct Record_140214DE0{char p[0x13a];unsigned char low,high;char tail[0x84];};struct Record_1400DD5D0{char p[0x144];};struct StatRecord;
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
__forceinline int Stat(Unit* unit){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(unit->version,356);if(!record)return 0;return sub_000000014020BB70(list,356<<16,(StatRecord*)record);}
inline void Dispatch(Args* args,bool forced){D2_ASSERT(args->target);for(auto link=args->target->quests;link;link=link->next){auto quest=link->quest;auto callback=quest->callbacks[args->event];if(callback&&(quest->active==1||forced))callback(quest,args);}}
// Same actual quest dispatch and difficulty-gated item path as verified3668B0, with caller-provided active override.
// 0x000000014031ADB0
void sub_000000014031ADB0(Args* args,bool forced){if(args->target&&args->target->type==4){auto record=sub_0000000140214DE0(args->game->version,args->target->classId);if(record->low&&record->high&&Stat(args->target)!=args->game->difficulty)return;}Dispatch(args,forced);}
