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
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_00000001416C32B8[];   // 0x00000001416C32B8

struct Node_140ED8B50
{
    const void* pVtbl;              // 0x00
    char pad0x08[0xB8];
    void* pExtra;                   // 0xC0
};

// Scalar deleting destructor of the kind-8 node: frees its extra block, then the node when bit 0 is set.
// 0x0000000140ED8B50
Node_140ED8B50* sub_0000000140ED8B50(Node_140ED8B50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C32B8;
    if (pThis->pExtra)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pExtra, 0);
        else
            sub_0000000140771F10(pThis->pExtra, 0);
        pThis->pExtra = nullptr;
    }
    pThis->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
