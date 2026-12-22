// A scalar deleting destructor: the destructor, then operator delete through the default allocator (inlined).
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
struct Object
{
    const void* pVtbl;
};
extern const char g_00000001417700C0[];   // 0x00000001417700C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x0000000140A989A0
Object* sub_0000000140A989A0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417700C0;
    sub_0000000140A7CCF0((char*)pObject + 0x8);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
