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

// Frees a block through the installed free hook, or the default free when none is installed.
inline void FreeBlock_1410625B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern const char g_00000001416CFCE0[];   // 0x00000001416CFCE0
extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Object_1410625B0
{
    const void* pVtbl;      // 0x00
    char a08[0x30];
    void* pBlock38;         // 0x38
    char a40[8];
    void* pBlock48;         // 0x48
    char a50[8];
    void* pBlock58;         // 0x58
};

// Scalar deleting destructor: frees the three owned blocks (last member first), restores the base vtable, then
// frees the object when bit 0 of the flags is set.
// 0x00000001410625B0
Object_1410625B0* sub_00000001410625B0(Object_1410625B0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416CFCE0;
    if (pThis->pBlock58)
    {
        FreeBlock_1410625B0(pThis->pBlock58);
        pThis->pBlock58 = nullptr;
    }
    if (pThis->pBlock48)
    {
        FreeBlock_1410625B0(pThis->pBlock48);
        pThis->pBlock48 = nullptr;
    }
    if (pThis->pBlock38)
    {
        FreeBlock_1410625B0(pThis->pBlock38);
        pThis->pBlock38 = nullptr;
    }
    pThis->pVtbl = g_000000014162FB10;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
