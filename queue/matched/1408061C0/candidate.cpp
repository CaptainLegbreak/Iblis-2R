// Scalar deleting destructor of a buffer owner: frees the buffer through the free hook (or the fallback), clears the
// pointer and the count, restores the base vtable, then operator delete through the default allocator (inlined).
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

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

extern void* g_0000000141756DC8[];   // 0x0000000141756DC8
extern const char g_0000000141756B78[];   // 0x0000000141756B78

struct Buffer_1408061C0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nCount;                             // 0x10
    int nCapacity;                          // 0x14
};

// 0x00000001408061C0
Buffer_1408061C0* sub_00000001408061C0(Buffer_1408061C0* pBuffer, unsigned int nFlags)
{
    pBuffer->pVtbl = g_0000000141756DC8;
    if (pBuffer->pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBuffer->pData, 0);
        else
            sub_00000001407E3030(pBuffer->pData, 0);
    }
    pBuffer->pData = nullptr;
    pBuffer->nCapacity = 0;
    pBuffer->pVtbl = g_0000000141756B78;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pBuffer);
    }
    return pBuffer;
}
