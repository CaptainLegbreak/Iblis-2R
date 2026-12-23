typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_00000001417B8FC0[];   // 0x00000001417B8FC0

struct Object_140FB6CD0
{
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
};

// Scalar deleting destructor: frees the buffer through the free hook, then the object when bit 0 of the flags is set.
// 0x0000000140FB6CD0
Object_140FB6CD0* sub_0000000140FB6CD0(Object_140FB6CD0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B8FC0;
    if (pThis->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, 0);
        else
            sub_00000001407E3030(pThis->pBuffer, 0);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
