#include "D2Assert.h"
struct sub_00000001402533C0_Data {char p0[0x1C];int state;int id;char p24[0x44];sub_00000001402533C0_Data* next;};
struct Data_140254A60 {char p0[0x1C];int state;char p20[0xB0];sub_00000001402533C0_Data* first;sub_00000001402533C0_Data* second;};
struct Unit_140254A60 {char p0[0x88];Data_140254A60* data;char p90[0x12D];unsigned char version;};
void sub_0000000140252850(unsigned char,void*); // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char,sub_00000001402533C0_Data*); // 0x0000000140253270
inline sub_00000001402533C0_Data* Find(Unit_140254A60* u,int id){D2_ASSERT(u);auto data=u->data;if(data && data->state<0 && id){for(auto p=data->first;p;p=p->next)if(p->id==id)return p;for(auto p=data->second;p;p=p->next)if(p->id==id)return p;}return 0;}
// Uses the actual verified two-list lookup body, specialized for state114.
// 0x0000000140465BF0
void sub_0000000140465BF0(Unit_140254A60* unit){auto entry=Find(unit,114);if(entry){sub_0000000140252850(unit->version,entry);if(entry->state>=0)STATLIST_FreeStatList(unit->version,entry);}}

