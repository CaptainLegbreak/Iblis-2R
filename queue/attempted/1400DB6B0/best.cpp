#include "D2Assert.h"
extern int g_0000000141E792A0; // 0x0000000141E792A0
struct Data_0F3400{char pad[0x50];int kind;};
struct Unit_0F3400{unsigned int type;char pad4[8];unsigned int mode;char pad10[0x28];Data_0F3400*data;};
struct Request_0F3400{unsigned int flags;unsigned int pad4;Unit_0F3400*source,*target;};
// Non-original inferred request/unit prefixes; actual retail asserts and global state transitions retained.
// 0x00000001400DB6B0
int sub_00000001400DB6B0(Request_0F3400*p){unsigned int flags=p->flags;if(flags&16){g_0000000141E792A0=0;return 0;}if(flags&4){g_0000000141E792A0=(p->target!=nullptr)+1;return 1;}if(flags&8){if(!g_0000000141E792A0&&!(flags&512))return 0;auto target=p->target;if(!target)return 1;if(target->type!=0&&target->type!=1&&target->type!=5)return 0;auto source=p->source;D2_ASSERT(source);D2_ASSERT(source->type!=5);if(source->data->kind==17)return 1;unsigned int mode=source->mode;if(((mode-2)&~5u)==0&&mode!=7)return 0;}return 1;}
