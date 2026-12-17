#include <intrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Control_1403595A0{virtual void v0();virtual void v1();virtual void Dispose();virtual void Delete();volatile long strong,weak;};
struct Shared_1403595A0{void* pointer;Control_1403595A0* control;~Shared_1403595A0(){auto p=control;if(p&&_InterlockedExchangeAdd(&p->strong,-1)==1){p->Dispose();if(_InterlockedExchangeAdd(&p->weak,-1)-1==0)p->Delete();}}};
struct Object_1403595A0{char prefix[0x10];Shared_1403595A0 shared;};
// non-original: inferred composed shared reference and scalar deleting-destructor adapter.
// 0x00000001403595A0
Object_1403595A0* sub_00000001403595A0(Object_1403595A0* self,unsigned flags){self->~Object_1403595A0();if(flags&1)GetAllocator()->Free(self);return self;}
