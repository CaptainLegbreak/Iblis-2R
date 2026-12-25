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

void sub_00000001414E8158(void* pMember);   // 0x00000001414E8158
// iblis: differs the verified tree declares void(); this call passes the member pointer in rcx
extern const char g_0000000141558BD0[];   // 0x0000000141558BD0
extern void* g_0000000141557B60[];   // 0x0000000141557B60

struct Object_140751B50
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x10];
    void* pAt18;                            // 0x18
    int nMode;                              // 0x20
    char pad24[4];
    void* pAt28;                            // 0x28
};

// Scalar deleting destructor: handles the member at 0x18 by mode, destroys the member at 0x28, installs the base
// vtable, then frees the object when bit 0 is set.
// 0x0000000140751B50
Object_140751B50* sub_0000000140751B50(Object_140751B50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141558BD0;
    if (pThis->nMode > 0)
    {
        sub_00000001414E8158(pThis->pAt18);
    }
    else if (pThis->nMode < 0)
    {
        void* p = pThis->pAt18;
        IAllocator* pAlloc = GetAllocator();
        if (p)
            pAlloc->Free(p);
    }
    sub_00000001414E8158(pThis->pAt28);
    pThis->pVtbl = (const char*)g_0000000141557B60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
