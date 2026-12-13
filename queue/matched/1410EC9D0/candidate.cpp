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
void sub_00000001411350A0(void* pMember);   // 0x00000001411350A0
void sub_0000000141135370(void* pObject);   // 0x0000000141135370

// Tears down the owned object, then frees it through the default allocator (created on first use).
// 0x00000001410EC9D0
void sub_00000001410EC9D0(char** ppObject)
{
    char* pObject = *ppObject;
    if (pObject)
    {
        sub_00000001411350A0(pObject + 0x20);
        sub_0000000141135370(pObject);
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pObject);
    }
}
