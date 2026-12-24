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
struct Table_1410C12C0;
void sub_00000001410C12C0(Table_1410C12C0* pThis);   // 0x00000001410C12C0
struct Table_1410C14A0;
void sub_00000001410C14A0(Table_1410C14A0* pThis);   // 0x00000001410C14A0

// Tears down the owned object, then frees it through the default allocator (created on first use).
// 0x0000000141094570
void sub_0000000141094570(void** ppObject)
{
    void* pObject = *ppObject;
    if (pObject)
    {
        sub_00000001410C12C0((Table_1410C12C0*)pObject);
        sub_00000001410C14A0((Table_1410C14A0*)pObject);
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pObject);
    }
}
