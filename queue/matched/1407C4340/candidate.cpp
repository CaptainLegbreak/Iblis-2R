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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern "C" __declspec(noreturn) void __cdecl _invalid_parameter_noinfo_noreturn();

[[noreturn]] void sub_00000001407C2090();   // 0x00000001407C2090

// The STL allocator's allocate for a block of 4 KB or more on the engine allocator: over-aligns it by hand to 32
// bytes and keeps the real start in the word before it.
// 0x00000001407C4340
void* sub_00000001407C4340(unsigned long long nBytes)
{
    unsigned long long nBlockSize = nBytes + 0x27;
    if (nBlockSize <= nBytes)
        sub_00000001407C2090();
    IAllocator* pAllocator = GetAllocator();
    if (!nBlockSize)
        nBlockSize = 1;
    const unsigned long long nContainer = reinterpret_cast<unsigned long long>(pAllocator->Allocate(nBlockSize, 0x10));
    if (!nContainer)
        _invalid_parameter_noinfo_noreturn();
    void* pAligned = reinterpret_cast<void*>((nContainer + 0x27) & ~static_cast<unsigned long long>(0x1F));
    static_cast<unsigned long long*>(pAligned)[-1] = nContainer;
    return pAligned;
}
