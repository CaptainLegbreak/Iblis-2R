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

extern const char g_000000014171DA28[];   // 0x000000014171DA28

struct IOwner_14136D3D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Release(unsigned int nId);   // +0x40
};

struct Object_14136D3D0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_14136D3D0* pOwner;               // 0x10
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, hands its id back to the owner
// through the owner's slot 8, then frees the object when asked to.
// 0x000000014136D3D0
Object_14136D3D0* sub_000000014136D3D0(Object_14136D3D0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014171DA28;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
