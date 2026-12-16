struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_000000014175FD70[];   // 0x000000014175FD70

struct Owned_141439900
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Object_141439900
{
    const void* pVtbl;                      // 0x00
    Owned_141439900* pOwned;                // 0x08
};

// Scalar deleting destructor: deletes the owned object, resets to the base class's vtable, then frees the object
// itself through the shared allocator when bit 0 of the flags is set.
// 0x0000000141439900
Object_141439900* sub_0000000141439900(Object_141439900* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        pObject->pOwned->DeletingDestructor(1);
    pObject->pVtbl = g_000000014175FD70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
