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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
extern void* g_00000001417D3F60[];   // 0x00000001417D3F60

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Object_1411CED30
{
    Object_1411CED30()
    {
        pVtbl = g_00000001417D3F60;
        pFirst = nullptr;
        nSecond = 0;
        nThird = 0;
        nCount = 0;
    }

    void** pVtbl;           // 0x00
    void* pFirst;           // 0x08
    int nCount;             // 0x10
    int nSecond;            // 0x14
    int nThird;             // 0x18
    int nUnused;            // 0x1C
};

// Allocates (0x20 bytes, 16-aligned) and constructs the object: vtable, then its fields zeroed.
// 0x00000001411CED30
Object_1411CED30* sub_00000001411CED30()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    if (pMemory)
        return new (pMemory) Object_1411CED30();
    return 0;
}
