#include <cstring>
void callback_43C260(); // 0x14043C260
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43C780(); // 0x14043C780
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43CFA0(); // 0x14043CFA0
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43CE10(); // 0x14043CE10
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43C450(); // 0x14043C450
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43C980(); // 0x14043C980
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43C680(); // 0x14043C680
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43D090(); // 0x14043D090
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_408F50(); // 0x140408F50
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43D3E0(); // 0x14043D3E0
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
void callback_43D3A0(); // 0x14043D3A0
// iblis: differs Address-only callback identity; full signature unknown, never invoked by this initializer.
extern char g_00000001419F8F20[]; // 0x1419F8F20
struct Init{char pad[0x12];bool enabled;char p2;unsigned short mode;char p3[2];int filter;char p4[4];unsigned char embedded[16];double pair;int value;char p5[0x22c];unsigned short guidCount;char p6[6];void* callbacks[15];void* chains;int sequence;char p7[4];void* status;void* active;void* seq;};
// Adapted from actual Codex a3q1.cpp ACT3Q1_InitQuestData; D2R embeds state, removes pool allocation, and changes callback/meta values.
// non-original: initialized prefix and address-only callback model.
// 0x14043D640
void sub_000000014043D640(Init* q){memset(q->callbacks,0,sizeof(q->callbacks));q->chains=g_00000001419F8F20;q->active=reinterpret_cast<void*>(&callback_43C260);q->status=reinterpret_cast<void*>(&callback_43C780);q->seq=reinterpret_cast<void*>(&callback_43CFA0);q->callbacks[4]=reinterpret_cast<void*>(&callback_43CE10);q->callbacks[0]=reinterpret_cast<void*>(&callback_43C450);q->callbacks[11]=reinterpret_cast<void*>(&callback_43C980);q->callbacks[3]=reinterpret_cast<void*>(&callback_43C680);q->callbacks[13]=reinterpret_cast<void*>(&callback_43D090);q->callbacks[10]=reinterpret_cast<void*>(&callback_408F50);q->callbacks[14]=reinterpret_cast<void*>(&callback_43D3E0);q->callbacks[9]=reinterpret_cast<void*>(&callback_43D3A0);memset(q->embedded,0,sizeof(q->embedded));q->enabled=true;q->mode=0;q->sequence=20;q->filter=16;q->guidCount=0;// non-original: volatile zero models the observed stack-backed double transfer.
volatile double zero=0;q->pair=zero;q->value=0;q->embedded[12]=1;q->embedded[1]=1;}
