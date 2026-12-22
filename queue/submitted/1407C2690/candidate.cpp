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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_000000014157AA04(void* pMember);   // 0x000000014157AA04
// iblis: differs the verified tree declares void(); this call passes the member pointer in rcx
extern const char g_00000001415E6BD0[];   // 0x00000001415E6BD0
extern const char g_00000001415E5B60[];   // 0x00000001415E5B60

struct Object_1407C2690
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
// 0x00000001407C2690
Object_1407C2690* sub_00000001407C2690(Object_1407C2690* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E6BD0;
    if (pThis->nMode > 0)
    {
        sub_000000014157AA04(pThis->pAt18);
    }
    else if (pThis->nMode < 0)
    {
        void* p = pThis->pAt18;
        IAllocator* pAlloc = GetAllocator();
        if (p)
            pAlloc->Free(p);
    }
    sub_000000014157AA04(pThis->pAt28);
    pThis->pVtbl = g_00000001415E5B60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
