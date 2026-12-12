struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

struct Holder_1406D6BE0
{
    char _pad00[0x08];
    void* pMemory;                  // 0x08
};

// Frees the held block, if any.
// 0x00000001406D6BE0
void sub_00000001406D6BE0(Holder_1406D6BE0* pHolder)
{
    void* pMemory = pHolder->pMemory;
    if (pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
}
