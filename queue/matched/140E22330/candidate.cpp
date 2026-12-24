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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores

extern const char g_00000001416C0EC8[];   // 0x00000001416C0EC8

inline void FreeMemory_140E22330(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// An object that owns two raw buffers.
struct Object_140E22330
{
    const void* pVtbl;                      // 0x00
    char pad08[0x48];
    void* pSecond;                          // 0x50
    char pad58[0x20];
    void* pFirst;                           // 0x78
};

// Scalar deleting destructor: frees both buffers, then the object when asked.
// 0x0000000140E22330
Object_140E22330* sub_0000000140E22330(Object_140E22330* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C0EC8;
    if (pThis->pFirst)
    {
        FreeMemory_140E22330(pThis->pFirst);
        pThis->pFirst = 0;
    }
    if (pThis->pSecond)
    {
        FreeMemory_140E22330(pThis->pSecond);
        pThis->pSecond = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
