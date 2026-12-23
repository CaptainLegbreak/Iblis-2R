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
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct Table_141145900;
void sub_0000000141145900(Table_141145900* pThis);   // 0x0000000141145900
struct Table_141145AE0;
void sub_0000000141145AE0(Table_141145AE0* pThis);   // 0x0000000141145AE0

// Tears down the owned object, then frees it through the default allocator (created on first use).
// 0x0000000141118D60
void sub_0000000141118D60(void** ppObject)
{
    void* pObject = *ppObject;
    if (pObject)
    {
        sub_0000000141145900((Table_141145900*)pObject);
        sub_0000000141145AE0((Table_141145AE0*)pObject);
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pObject);
    }
}
