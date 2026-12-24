#include "D2Assert.h"
// Non-original minimal unit/extended-list layout; actual shared FindState source shape used.
struct StatList{char pad[0x1c];int flags;int state;char p24[0x44];StatList* next;char gap[0x60];StatList* first;StatList* last;};struct Unit{int type;char p4[4];int id;char pc[0x7c];StatList* stats;char tail[0x12d];unsigned char version;};
struct StatList_14020D7D0;
StatList* sub_000000014020D7D0(void*,int,int,int); // 0x000000014020D7D0
void sub_000000014020DFF0(Unit*,StatList*,int); // 0x000000014020DFF0
int sub_000000014020E3E0(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
inline StatList* FindState(StatList* ex){auto p=ex->first;while(p){if(p->state==189)break;p=p->next;}if(!p){p=ex->last;while(p){if(p->state==189)break;p=p->next;}}return p;}
inline StatList* GetState(Unit* unit){D2_ASSERT(unit);auto list=unit->stats;if(list&&list->flags<0)return FindState(list);return nullptr;}
// 0x00000001403E12D0
void sub_00000001403E12D0(Unit* unit,int value){if(!value)return;auto list=GetState(unit);if(!list){list=sub_000000014020D7D0(nullptr,0,unit->type,unit->id);if(!list)return;list->state=189;sub_000000014020DFF0(unit,list,1);}sub_000000014020E3E0(unit->version,list,367,value,0);}
