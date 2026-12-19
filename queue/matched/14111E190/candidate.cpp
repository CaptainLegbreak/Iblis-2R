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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
struct Object_141115760;
void sub_0000000141115760(Object_141115760* pObject);   // 0x0000000141115760

// 0x000000014111E190
void* sub_000000014111E190(void* pObject, unsigned int nFlags)
{
    sub_0000000141115760(reinterpret_cast<Object_141115760*>((char*)pObject + 0x8));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
