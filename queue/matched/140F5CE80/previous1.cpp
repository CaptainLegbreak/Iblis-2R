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
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417B08B0[];   // 0x00000001417B08B0

struct Node_140F5CE80
{
    const void* pVtbl;              // 0x00
    char pad0x08[0xB8];
    void* pExtra;                   // 0xC0
};

// Scalar deleting destructor of the kind-8 node: frees its extra block, then the node when bit 0 is set.
// 0x0000000140F5CE80
Node_140F5CE80* sub_0000000140F5CE80(Node_140F5CE80* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B08B0;
    if (pThis->pExtra)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pExtra, 0);
        else
            sub_00000001407E3030(pThis->pExtra, 0);
        pThis->pExtra = nullptr;
    }
    pThis->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
