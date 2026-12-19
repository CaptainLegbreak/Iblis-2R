struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern "C" __declspec(noreturn) void __cdecl _invalid_parameter_noinfo_noreturn();

// The STL allocator's deallocate on the engine allocator: a block of 4 KB or more was over-aligned by hand, so
// its real start sits in the word before it (checked against the 32-byte limit).
// 0x00000001407C3A90
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes)
{
    if (nBytes >= 0x1000)
    {
        const unsigned long long nContainer = static_cast<unsigned long long*>(pMemory)[-1];
        const unsigned long long nBackShift = reinterpret_cast<unsigned long long>(pMemory) - nContainer;
        if (!(nBackShift >= 8 && nBackShift <= 0x27))
            _invalid_parameter_noinfo_noreturn();
        pMemory = reinterpret_cast<void*>(nContainer);
    }
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
