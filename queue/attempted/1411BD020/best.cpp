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

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0
// non-original: class deallocation view inlines the engine global-delete body, whose global replacement stays out of line here.
struct ProtoString_1413B9650{char*pData;unsigned long long nSize,nCapacity;char aInline[16];~ProtoString_1413B9650(){if(static_cast<long long>(nCapacity)>=0){auto p=pData;sub_0000000140BB4BD0()->Free(p);}}static void operator delete(void*p)noexcept{GetAllocator()->Free(p);}};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
extern const char g_00000001417D1920[]; // 0x00000001417D1920
// non-original: volatile and branch-local vtable views retain observed compiler-written destruction phases and comparison flags.
struct Base_1411BD020{const void*volatile pVtbl;~Base_1411BD020(){pVtbl=g_000000014176C5F0;}};
struct Unknown_1411BD020{void*p;~Unknown_1411BD020(){sub_0000000140A7CCF0(this);}};
struct Message_1411BD020:Base_1411BD020{Unknown_1411BD020 unknown;unsigned n10,n14;ProtoString_1413B9650*text;~Message_1411BD020();};
// 0x00000001411BD020
Message_1411BD020::~Message_1411BD020(){if(text!=g_0000000141DEAF58){pVtbl=g_00000001417D1920;delete text;}else pVtbl=g_00000001417D1920;}
