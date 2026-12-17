#include <cstring>
void callback_386970(); // 0x140386970
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_432550(); // 0x140432550
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_432400(); // 0x140432400
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_431D20(); // 0x140431D20
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_432670(); // 0x140432670
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_431950(); // 0x140431950
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_4326D0(); // 0x1404326D0
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_4317B0(); // 0x1404317B0
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
void callback_387020(); // 0x140387020
// iblis: differs Address-only identity; full callback signature unknown and never invoked here.
extern char g_00000001419F73C0[]; // 0x1419F73C0
struct Init{char pad[0x12];bool enabled;char p2;unsigned short mode;char p3[2];int filter;char p4[4];char embedded[40];char p5[0x228];void* callbacks[15];void* chains;int sequence;char p6[4];void* extra;void* active;void* seq;};
// Adapted from actual Codex ACT4Q2_InitQuestData: D2R embeds initialized state and removes pool allocation.
// non-original: partial D2R state and address-only callback model.
// 0x140432770
void sub_0000000140432770(Init* q){memset(q->callbacks,0,sizeof(q->callbacks));q->chains=g_00000001419F73C0;q->callbacks[10]=reinterpret_cast<void*>(&callback_386970);q->callbacks[3]=reinterpret_cast<void*>(&callback_432550);q->callbacks[8]=reinterpret_cast<void*>(&callback_432400);q->callbacks[0]=reinterpret_cast<void*>(&callback_431D20);q->callbacks[2]=reinterpret_cast<void*>(&callback_432670);q->callbacks[11]=reinterpret_cast<void*>(&callback_431950);q->callbacks[13]=reinterpret_cast<void*>(&callback_4326D0);q->active=reinterpret_cast<void*>(&callback_4317B0);q->seq=reinterpret_cast<void*>(&callback_387020);memset(q->embedded,0,32);
// non-original: volatile scalar models the observed stack-backed zero transfer.
volatile double zero=0;*reinterpret_cast<double*>(q->embedded+32)=zero;q->enabled=true;q->mode=0x401;q->sequence=25;q->extra=nullptr;q->filter=24;}
