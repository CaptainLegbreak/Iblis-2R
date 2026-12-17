#include <new>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_00000001417D5240[]; // 0x00000001417D5240

struct Base{const void* vptr;void* unknown;Base():vptr(g_00000001417D5240),unknown(nullptr){}};
struct Message:Base{static void* operator new(unsigned long long size,const std::nothrow_t&) noexcept{return GetAllocator()->Allocate(size,16);}unsigned long long a,b;ProtoString_1413B9650* first;ProtoString_1413B9650* second;void* c;void* d;unsigned e;unsigned gap;void* f;unsigned g;Message(){c=nullptr;d=nullptr;e=0;sub_0000000140713320();auto empty=g_0000000141DEAF58;a=0;first=empty;second=empty;b=0;g=0;f=nullptr;}};

// Inferred58B generated message factory; allocation extent/16B alignment and initialized offsets are observed, class identity unknown.
// 0x00000001411D6770
Message* sub_00000001411D6770(){return new(std::nothrow)Message;}





