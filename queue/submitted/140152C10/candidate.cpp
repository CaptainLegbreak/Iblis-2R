struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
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

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Entry_140152C10
{
    void* p;

    static void* operator new[](unsigned long long nSize) noexcept
    {
        IAllocator* pAllocator = GetAllocator();
        if (nSize == 0)
            nSize = 1;
        return pAllocator->Alloc(nSize, 16);
    }
};

struct Table_140152C10
{
    Entry_140152C10* pEntries;              // 0x00

    explicit Table_140152C10(unsigned long long nCount);
};

// Allocates nCount zeroed entries.
// 0x0000000140152C10
Table_140152C10::Table_140152C10(unsigned long long nCount)
    : pEntries(new Entry_140152C10[nCount]())
{
}
