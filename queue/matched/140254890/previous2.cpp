#include "D2Assert.h"
// Non-original minimal extended state-list prefixes; real removal/free callees retained.
struct List{char pad[0x1c];int flags,state;char p24[0x44];List* next;char p70[0x60];List* first;};struct Unit{char pad[0x88];List* stats;char tail[0x12d];unsigned char version;};struct sub_00000001402533C0_Data;
void sub_000000014029D1C0(void*,int,int); // 0x000000014029D1C0
void STATLIST_FreeStatList(unsigned char,sub_00000001402533C0_Data*); // 0x0000000140253270
// 0x0000000140254890
void sub_0000000140254890(Unit* unit){D2_ASSERT(unit);auto extended=unit->stats;if(!extended||!(extended->flags&2))return;auto list=extended->first;while(list){auto next=list->next;if(list->flags&4){if(list->state)sub_000000014029D1C0(unit,list->state,0);if(list->flags>=0)STATLIST_FreeStatList(unit->version,(sub_00000001402533C0_Data*)list);next=extended->first;}list=next;}extended->flags&=~2;}
