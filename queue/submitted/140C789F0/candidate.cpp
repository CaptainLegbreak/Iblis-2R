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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
extern const char g_000000014175FD70[];   // 0x000000014175FD70

struct sub_0000000140C789F0_Obj
{
    const void* pVtbl;
    void* p8;
    const void* pSecondVtbl;
};

// Scalar deleting destructor: restores both vtables, then frees the object through the default allocator.
// 0x0000000140C789F0
sub_0000000140C789F0_Obj* sub_0000000140C789F0(sub_0000000140C789F0_Obj* pThis, unsigned int nFlags)
{
    pThis->pSecondVtbl = g_000000014175CFD0;
    pThis->pVtbl = g_000000014175FD70;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pThis);
    }
    return pThis;
}
