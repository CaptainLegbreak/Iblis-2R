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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void* sub_00000001414280D0(void* pMemory);   // 0x00000001414280D0

// Allocates a 0x70-byte object through the global allocator and constructs it.
// 0x0000000141428320
void* sub_0000000141428320()
{
    void* pMemory = GetAllocator()->Alloc(0x70, 16);
    if (pMemory)
        return sub_00000001414280D0(pMemory);
    return nullptr;
}
