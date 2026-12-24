typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_00000001416CB9E0[];   // 0x00000001416CB9E0

struct Object_140F329A0
{
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
};

// Scalar deleting destructor: frees the buffer through the free hook, then the object when bit 0 of the flags is set.
// 0x0000000140F329A0
Object_140F329A0* sub_0000000140F329A0(Object_140F329A0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416CB9E0;
    if (pThis->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pBuffer, 0);
        else
            sub_0000000140771F10(pThis->pBuffer, 0);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
