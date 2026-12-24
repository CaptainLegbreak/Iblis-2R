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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Entry_140127B90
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

struct Table_140127B90
{
    Entry_140127B90* pEntries;              // 0x00

    explicit Table_140127B90(unsigned long long nCount);
};

// Allocates nCount zeroed entries.
// 0x0000000140127B90
Table_140127B90::Table_140127B90(unsigned long long nCount)
    : pEntries(new Entry_140127B90[nCount]())
{
}
