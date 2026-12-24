#include "D2Assert.h"
struct List {char p0[0x1C];int state;int id;char p24[0x44];List* next;};
struct Data_14020EC20 {char p0[0x1C];int state;char p20[0x70];List* first;List* second;};
struct Unit_14020EC20 {char p0[0x88];Data_14020EC20* data;char p90[0x12D];unsigned char version;};
void sub_000000014020D2B0(unsigned char,void*); // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char v,List*self);   // 0x000000014020D610
inline List* Find(Unit_14020EC20* u,int id){D2_ASSERT(u);auto data=u->data;if(data && data->state<0 && id){for(auto p=data->first;p;p=p->next)if(p->id==id)return p;for(auto p=data->second;p;p=p->next)if(p->id==id)return p;}return 0;}
// Uses the actual verified two-list lookup body, specialized for state114.
// 0x000000014041A450
void sub_000000014041A450(Unit_14020EC20* unit){auto entry=Find(unit,114);if(entry){sub_000000014020D2B0(unit->version,entry);if(entry->state>=0)STATLIST_FreeStatList(unit->version, entry);}}
