#include "D2Assert.h"
// Non-original minimal stat-list owner/state and unit prefixes.
struct StatList{char p0[0xc];int ownerId,layer;char p14[8];int flags,state;char p24[0x44];StatList* next;char gap[0x20];StatList* first;};struct Unit{int type;char p4[4];int id;char pc[0x7c];StatList* stats;char tail[0x12d];unsigned char version;};
StatList* sub_000000014020D7D0(int,int,int,int); // 0x000000014020D7D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014020DFF0(Unit*,StatList*,int); // 0x000000014020DFF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
void sub_0000000140238EB0(Unit*,const void*,int); // 0x0000000140238EB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// 0x000000014036A9E0
void sub_000000014036A9E0(Unit* unit,int value,int layer){D2_ASSERT(unit);auto ex=unit->stats;int id=unit->id;if(ex&&ex->flags<0){for(auto list=ex->first;list;list=list->next){if(list->state==0&&list->ownerId==id&&list->layer!=-1&&list->layer==layer)return;}}auto list=sub_000000014020D7D0(4,0,unit->type,id);if(list){list->state=0;list->layer=layer;sub_000000014020DFF0(unit,list,1);STATLIST_SetStatValue(unit->version,list,68,value,0);sub_0000000140238EB0(unit,"",0);}}
