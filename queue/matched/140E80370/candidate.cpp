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
void sub_0000000140ED7BB0(void* pMember);   // 0x0000000140ED7BB0

extern const char g_00000001416C2630[];   // 0x00000001416C2630

struct Object_140E80370
{
    const void* pVtbl;              // 0x00
    char unk0x08[8];
    void* pAt10;                    // 0x10
    char unk0x18[0x10];
    void* pAt28;                    // 0x28
    char unk0x30[0x10];
    void* pAt40;                    // 0x40
};

// Scalar deleting destructor: clears the pointer at 0x40, destroys the member at 0x28, frees the block at 0x10
// through the free hook, then frees the object when bit 0 is set.
// 0x0000000140E80370
Object_140E80370* sub_0000000140E80370(Object_140E80370* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C2630;
    if (pThis->pAt40)
        pThis->pAt40 = 0;
    if (pThis->pAt28)
    {
        sub_0000000140ED7BB0(pThis->pAt28);
        pThis->pAt28 = 0;
    }
    if (pThis->pAt10)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pAt10, 0);
        else
            sub_0000000140771F10(pThis->pAt10, 0);
        pThis->pAt10 = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
