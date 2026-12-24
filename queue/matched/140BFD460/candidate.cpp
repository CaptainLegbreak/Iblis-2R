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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_000000014169B820[];   // 0x000000014169B820
extern const char g_0000000141670118[];   // 0x0000000141670118
extern const char g_0000000141672B70[];   // 0x0000000141672B70

struct sub_0000000140BFD460_Obj
{
    const void* pVtbl;
    void* p8;
    const void* pSecondVtbl;
};

// Scalar deleting destructor: restores both vtables, then frees the object through the default allocator.
// 0x0000000140BFD460
sub_0000000140BFD460_Obj* sub_0000000140BFD460(sub_0000000140BFD460_Obj* pThis, unsigned int nFlags)
{
    pThis->pSecondVtbl = g_0000000141670118;
    pThis->pVtbl = g_0000000141672B70;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pThis);
    }
    return pThis;
}
