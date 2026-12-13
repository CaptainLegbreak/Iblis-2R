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
void sub_0000000140B23EB0(void* a1);   // 0x0000000140B23EB0

// Scalar deleting destructor: tears the object down, then frees it through the default allocator.
// 0x0000000140B23E50
void* sub_0000000140B23E50(void* pThis, unsigned int nFlags)
{
    sub_0000000140B23EB0(pThis);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
