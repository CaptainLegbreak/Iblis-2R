#include <cstdlib>
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BAE0(Instance_1415BB0D0*); // 0x000000014085BAE0
void sub_00000001415BB0D0(); // 0x00000001415BB0D0
// non-original: static holder models the observed singleton pointer construction and actual cleanup registration.
struct Holder{Instance_1415BB0D0* value;Holder(){auto p=static_cast<Instance_1415BB0D0*>(GetAllocator()->Alloc(0x1290B0,16));if(p)p=sub_000000014085BAE0(p);value=p;std::atexit(sub_00000001415BB0D0);}};
// 0x000000014085BA30
Instance_1415BB0D0* sub_000000014085BA30(){static Holder holder;return holder.value;}



