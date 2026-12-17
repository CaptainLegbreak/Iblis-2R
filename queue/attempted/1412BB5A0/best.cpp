#include <intrin.h>
// non-original: barrier preserves the observed default-string load before the arena reset.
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
// iblis: differs the verified real definition returns the pointer, discarded here.
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_00000001417F4FD0[]; // 0x00000001417F4FD0
struct String_1412BB5A0{void* pArena;ProtoString_1413B9650* pValue;void Initialize(){sub_0000000140713320();auto* p=g_0000000141DEAF58;_ReadWriteBarrier();pArena=nullptr;pValue=p;}};
struct Node_1412BB5A0{const void* pVtbl;void* p8;String_1412BB5A0 text;void* p20;void* p28;unsigned int n30,n34,n38,n3C;Node_1412BB5A0():pVtbl(g_00000001417F4FD0),p8(nullptr),p20(nullptr),p28(nullptr),n30(0){text.Initialize();n38=1;}};
// 0x00000001412BB5A0
Node_1412BB5A0* sub_00000001412BB5A0(){void* p=GetAllocator()->Alloc(64,16);return p?new(p)Node_1412BB5A0:nullptr;}
