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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141672B70[];   // 0x0000000141672B70

struct Owned_1413AAAD0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Object_1413AAAD0
{
    const void* pVtbl;                      // 0x00
    Owned_1413AAAD0* pOwned;                // 0x08
};

// Scalar deleting destructor: deletes the owned object, resets to the base class's vtable, then frees the object
// itself through the shared allocator when bit 0 of the flags is set.
// 0x00000001413AAAD0
Object_1413AAAD0* sub_00000001413AAAD0(Object_1413AAAD0* pObject, unsigned int nFlags)
{
    if (pObject->pOwned)
        pObject->pOwned->DeletingDestructor(1);
    pObject->pVtbl = g_0000000141672B70;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
