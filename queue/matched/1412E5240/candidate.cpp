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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
struct Object
{
    const void* pVtbl;
};
extern const char g_000000014164BCD0[];   // 0x000000014164BCD0
void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters

// 0x00000001412E5240
Object* sub_00000001412E5240(Object* pObject, unsigned int nFlags)
{
    Member_14006EFD0((char*)pObject + 0x10);
    pObject->pVtbl = g_000000014164BCD0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
