inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator_140727C00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator_140727C00 {const void* table;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator_140727C00 g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator_140727C00* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator_140727C00* GetAllocator_140727C00(){if(!g_0000000141F2E780){g_0000000141F2E6B8.table=g_0000000141788AB8;g_0000000141F2E780=(IAllocator_140727C00*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_000000014174E620[]; // 0x000000014174E620
// Non-original explicit generated-message layout and vtable view.
struct Message_140727C00 {const void* table;unsigned long long zero8,zero10;ProtoString_1413B9650* strings[3];unsigned short flags;Message_140727C00(){zero8=0;table=g_000000014174E620;sub_0000000140713320();zero10=0;strings[0]=g_0000000141DEAF58;strings[1]=g_0000000141DEAF58;strings[2]=g_0000000141DEAF58;flags=0;}};
struct Owner_140727C00 {char unknown[16];unsigned flags;char unknown14[0x48-0x14];Message_140727C00* message;};
// Lazily constructs the flagged nested message.
// 0x0000000140727C00
Message_140727C00* sub_0000000140727C00(Owner_140727C00* p){p->flags|=16;if(!p->message){auto allocator=GetAllocator_140727C00();auto memory=allocator->Allocate(56,16);p->message=new(memory)Message_140727C00;}return p->message;}
