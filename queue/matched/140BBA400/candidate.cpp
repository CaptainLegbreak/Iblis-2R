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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8

struct sub_0000000140BBA400_Buffer
{
    void* pData;
    unsigned long long nSize;
};

// Frees the buffer through the default allocator and clears it.
// 0x0000000140BBA400
void sub_0000000140BBA400(sub_0000000140BBA400_Buffer* pThis)
{
    void* pData = pThis->pData;
    if (pData)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pData);
    }
    pThis->pData = 0;
    pThis->nSize = 0;
}
