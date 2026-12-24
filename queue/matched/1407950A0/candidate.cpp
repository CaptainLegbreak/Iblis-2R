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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

extern void* g_0000000141669D18[];   // 0x0000000141669D18
extern const char g_00000001416699F8[];   // 0x00000001416699F8

struct Buffer_1407950A0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nCount;                             // 0x10
    int nCapacity;                          // 0x14
};

// 0x00000001407950A0
Buffer_1407950A0* sub_00000001407950A0(Buffer_1407950A0* pBuffer, unsigned int nFlags)
{
    pBuffer->pVtbl = g_0000000141669D18;
    if (pBuffer->pData)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBuffer->pData, 0);
        else
            sub_0000000140771F10(pBuffer->pData, 0);
    }
    pBuffer->pData = nullptr;
    pBuffer->nCapacity = 0;
    pBuffer->pVtbl = g_00000001416699F8;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pBuffer);
    }
    return pBuffer;
}
