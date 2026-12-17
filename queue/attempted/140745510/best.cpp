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
extern const char g_000000014174F6C0[]; // 0x000000014174F6C0
struct Object_140745510{const void* pVtbl;void* p8;void* p10;ProtoString_1413B9650* p18;ProtoString_1413B9650* p20;void* p28;void* p30;void* p38;unsigned int n40,n44;Object_140745510():pVtbl(g_000000014174F6C0),p8(nullptr),p30(nullptr),p38(nullptr),n40(0){sub_0000000140713320();auto* pEmpty=g_0000000141DEAF58;p10=nullptr;p18=pEmpty;p20=pEmpty;p28=nullptr;}};
// 0x0000000140745510
Object_140745510* sub_0000000140745510(){void* p=GetAllocator()->Alloc(72,16);return p?new(p)Object_140745510:nullptr;}
