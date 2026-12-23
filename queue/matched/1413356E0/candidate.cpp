struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Member_141335840{char data[32];};
void sub_0000000141335840(Member_141335840*); // 0x141335840
struct Message_141422AC0;
void sub_0000000141422AC0(Message_141422AC0* pMessage);   // 0x0000000141422AC0
extern const char g_000000014175CFD0[]; // 0x14175CFD0
struct Block_1413356E0{void*data;unsigned long long count;long long capacity;void Release(){if(capacity>=0){auto p=data;sub_0000000140BB4BD0()->Free(p);data=0;}}};
struct Object_1413356E0{const void*vtbl;char base[136];Block_1413356E0 first;Member_141335840 firstCleanup;Block_1413356E0 second;Member_141335840 secondCleanup;};
// non-original: inferred destructor-member view, nested cleanup sizes grounded by adjacent offsets.
// 0x1413356E0
void sub_00000001413356E0(Object_1413356E0*p){sub_0000000141335840(&p->secondCleanup);p->second.Release();sub_0000000141335840(&p->firstCleanup);p->first.Release();sub_0000000141422AC0((Message_141422AC0*)p->base);p->vtbl=g_000000014175CFD0;}

