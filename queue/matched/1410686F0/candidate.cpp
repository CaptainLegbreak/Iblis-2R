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
void sub_00000001410B0A60(void* pMember);   // 0x00000001410B0A60
struct Table_1410B0D30
{
    void Destroy();   // 0x00000001410B0D30
};

// Tears down the owned object, then frees it through the default allocator (created on first use).
// 0x00000001410686F0
void sub_00000001410686F0(char** ppObject)
{
    char* pObject = *ppObject;
    if (pObject)
    {
        sub_00000001410B0A60(pObject + 0x20);
        ((Table_1410B0D30*)pObject)->Destroy();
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
