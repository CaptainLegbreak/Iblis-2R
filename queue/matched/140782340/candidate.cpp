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

inline void FreeMemory_0000000140782340(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

extern const char g_00000001416692D0[];   // 0x00000001416692D0
extern const char g_000000014164BCD0[];   // 0x000000014164BCD0

struct Object_0000000140782340
{
    const void* pVtbl;                      // 0x00
    char aUnk008[0x28 - 0x08];
    char tArray28[0x40 - 0x28];             // 0x28
    char tArray40[0xA8 - 0x40];             // 0x40
    char tArrayA8[0x138 - 0xA8];            // 0xA8
    void* pBuffer;                          // 0x138
};

// Scalar deleting destructor: frees the buffer at +0x138, destroys the three small arrays, drops to the base vtable and
// frees the object through the default allocator when bit 0 is set.
// 0x0000000140782340
Object_0000000140782340* sub_0000000140782340(Object_0000000140782340* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416692D0;
    if (pThis->pBuffer)
    {
        FreeMemory_0000000140782340(pThis->pBuffer);
        pThis->pBuffer = nullptr;
    }
    sub_000000014077F7A0((SmallArray_000000014077F7A0*)pThis->tArrayA8);
    sub_000000014077F7A0((SmallArray_000000014077F7A0*)pThis->tArray40);
    sub_000000014077F7A0((SmallArray_000000014077F7A0*)pThis->tArray28);
    pThis->pVtbl = g_000000014164BCD0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
