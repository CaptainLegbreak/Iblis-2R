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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_000000014169B820[];   // 0x000000014169B820

struct sub_0000000140B403B0_Buffer
{
    void* pData;
    unsigned long long nSize;
};

// Frees the buffer through the default allocator and clears it.
// 0x0000000140B403B0
void sub_0000000140B403B0(sub_0000000140B403B0_Buffer* pThis)
{
    void* pData = pThis->pData;
    if (pData)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pData);
    }
    pThis->pData = 0;
    pThis->nSize = 0;
}
