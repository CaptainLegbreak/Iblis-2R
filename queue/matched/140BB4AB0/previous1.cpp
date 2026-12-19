struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void* Realloc(void* pMemory, unsigned long long nSize, unsigned long long nAlign);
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

// realloc-style entry on the global allocator: allocates (at least 1 byte) when there is no block, frees it when the
// new size is 0, otherwise resizes it with 0x10 bytes added. The first parameter is unused.
// 0x0000000140BB4AB0
void* sub_0000000140BB4AB0(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator* pAllocator = GetAllocator();
    if (!pMemory)
        return pAllocator->Alloc(nSize ? nSize : 1, nAlign);
    if (!nSize)
    {
        pAllocator->Free(pMemory);
        return nullptr;
    }
    return pAllocator->Realloc(pMemory, nSize + 0x10, nAlign);
}
