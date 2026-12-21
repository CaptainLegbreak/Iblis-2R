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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores

extern const char g_00000001417AE4C0[];   // 0x00000001417AE4C0

inline void FreeMemory_140EA6600(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// An object that owns two raw buffers.
struct Object_140EA6600
{
    const void* pVtbl;                      // 0x00
    char pad08[0x48];
    void* pSecond;                          // 0x50
    char pad58[0x20];
    void* pFirst;                           // 0x78
};

// Scalar deleting destructor: frees both buffers, then the object when asked.
// 0x0000000140EA6600
Object_140EA6600* sub_0000000140EA6600(Object_140EA6600* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417AE4C0;
    if (pThis->pFirst)
    {
        FreeMemory_140EA6600(pThis->pFirst);
        pThis->pFirst = 0;
    }
    if (pThis->pSecond)
    {
        FreeMemory_140EA6600(pThis->pSecond);
        pThis->pSecond = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
