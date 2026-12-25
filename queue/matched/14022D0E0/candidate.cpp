#include "D2Assert.h"
struct Unit {int type;unsigned id;char pad8[0x1b5];unsigned char version;};
struct Record_140214DE0 {char pad[0x12e];short type;char tail[0x1c0-0x130];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
struct Record_140226B90 {char pad[9];unsigned char value,first,second;char tail[0xe8-12];};
Record_140226B90* sub_0000000140226B90(unsigned char,int); // 0x0000000140226B90
inline int ItemType(Unit* u){switch(u?u->type:6){case 4:{auto r=sub_0000000140214DE0(u->version,u->id);int result=-1;D2_ASSERT(r); result=r->type;return result;}default:return 0;}}
inline int Value(Unit* u){auto r=sub_0000000140226B90(u->version,ItemType(u));if(!r)return 0;return r->value;}
inline void AllowedLocations(Unit* u,unsigned char* a,unsigned char* b){if(u&&u->type==4){auto r=sub_0000000140226B90(u->version,ItemType(u));if(!r){*a=0;*b=0;return;}*a=r->first;*b=r->second;return;}*a=0;*b=0;}
// From Codex ITEMS_IsBodyItem0062FDF0 with actual AllowedBodyLocations0062EA80 inline body.
// 0x000000014022D0E0
int sub_000000014022D0E0(Unit* u){if(u&&u->type==4){unsigned char a=0,b=0;AllowedLocations(u,&a,&b);if(a||b){auto r=sub_0000000140226B90(u->version,ItemType(u));if(r)return r->value;}}return 0;}
