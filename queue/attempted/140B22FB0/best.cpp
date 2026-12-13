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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30

struct Owner_140B22FB0
{
    char aUnk00[0x8];
    char aArray[0x20];                          // 0x08
};

// Scalar deleting destructor: destroys the array at +0x08, then frees through the default allocator when bit 0 is set.
// 0x0000000140B22FB0
Owner_140B22FB0* sub_0000000140B22FB0(Owner_140B22FB0* pObject, unsigned int nFlags)
{
    sub_000000014005CC30((DynArray*)pObject->aArray);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
