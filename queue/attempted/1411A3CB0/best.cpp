#include <intrin.h>
// non-original: barrier preserves the observed default load before metadata initialization.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}


#include <new>
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
// iblis: differs verified initializer returns the default pointer; this caller discards it.
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_00000001417CE1B0[]; // 0x00000001417CE1B0
struct Object_1411A3CB0{const void* pVtbl;void* p8;void* p10;void* p18;ProtoString_1413B9650* p20;void* p28;void* p30;int n38,n3C;void* p40;Object_1411A3CB0():pVtbl(g_00000001417CE1B0),p8(nullptr),p28(nullptr),p30(nullptr),n38(0){sub_0000000140713320();auto d=g_0000000141DEAF58;_ReadWriteBarrier();p10=nullptr;p20=d;p18=nullptr;p40=nullptr;}};
// 0x00000001411A3CB0
Object_1411A3CB0* sub_00000001411A3CB0(){void* p=GetAllocator()->Alloc(72,16);return p?new(p)Object_1411A3CB0:nullptr;}
