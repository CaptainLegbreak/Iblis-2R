#include "D2Assert.h"
// Non-original minimal extended state-list prefixes; real removal/free callees retained.
struct List{char pad[0x1c];int flags,state;char p24[0x44];List* next;char p70[0x20];List* first;};struct Unit{char pad[0x88];List* stats;char tail[0x12d];unsigned char version;};struct sub_000000014020D770_Data;
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void STATLIST_FreeStatList(unsigned char v,List*self);   // 0x000000014020D610
// 0x000000014020EA50
void sub_000000014020EA50(Unit* unit){D2_ASSERT(unit);auto extended=unit->stats;if(!extended||!(extended->flags&2))return;auto list=extended->first;while(list){auto next=list->next;if(list->flags&4){if(list->state)sub_00000001402554A0((D2UnitStrc*)unit, list->state, 0);if(list->flags>=0)STATLIST_FreeStatList(unit->version, (List*)((sub_000000014020D770_Data*)list));next=extended->first;}list=next;}extended->flags&=~2;}
