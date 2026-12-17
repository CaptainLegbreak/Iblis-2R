#include <cstring>
inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator_1404E56B0 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator_1404E56B0 {const void* table;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator_1404E56B0 g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator_1404E56B0* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator_1404E56B0* GetAllocator_1404E56B0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.table=g_0000000141788AB8;g_0000000141F2E780=(IAllocator_1404E56B0*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_000000014174E620[]; // 0x000000014174E620
// Non-original explicit generated-message layout and vtable view.
struct Message_1404E56B0 {const void* table;void* zero8;unsigned int hasBits,cached;ProtoString_1413B9650* strings[3];bool flagA,flagB;Message_1404E56B0(){table=g_000000014174E620;zero8=0;sub_0000000140713320();auto empty=g_0000000141DEAF58;hasBits=0;cached=0;strings[0]=empty;strings[1]=empty;strings[2]=empty;memset(&flagA,0,2);}};
struct Owner_1404E56B0 {char unknown[16];unsigned flags;char unknown14[0x20-0x14];Message_1404E56B0* message;};
// Lazily constructs the flagged nested message.
// 0x00000001404E56B0
Message_1404E56B0* sub_00000001404E56B0(Owner_1404E56B0* p){p->flags|=2;if(!p->message){auto allocator=GetAllocator_1404E56B0();auto memory=allocator->Allocate(56,16);p->message=new(memory)Message_1404E56B0;}return p->message;}






