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
struct Object
{
    const void* pVtbl;
};
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0
void Member_140079D20(void* pObject);   // 0x0000000140085E30
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters

// 0x0000000141360F40
Object* sub_0000000141360F40(Object* pObject, unsigned int nFlags)
{
    Member_140079D20((char*)pObject + 0x10);
    pObject->pVtbl = g_000000014175CFD0;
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
