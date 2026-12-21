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

inline void FreeMemory_00000001407F3460(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

extern const char g_00000001417563F8[];   // 0x00000001417563F8
extern const char g_00000001417388B0[];   // 0x00000001417388B0

struct Object_00000001407F3460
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
// 0x00000001407F3460
Object_00000001407F3460* sub_00000001407F3460(Object_00000001407F3460* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417563F8;
    if (pThis->pBuffer)
    {
        FreeMemory_00000001407F3460(pThis->pBuffer);
        pThis->pBuffer = nullptr;
    }
    sub_00000001407F08C0((SmallArray_00000001407F08C0*)pThis->tArrayA8);
    sub_00000001407F08C0((SmallArray_00000001407F08C0*)pThis->tArray40);
    sub_00000001407F08C0((SmallArray_00000001407F08C0*)pThis->tArray28);
    pThis->pVtbl = g_00000001417388B0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
