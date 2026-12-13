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

extern const char g_000000014180B5F0[];   // 0x000000014180B5F0

struct IOwner_1414012D0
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

struct Object_1414012D0
{
    const void* pVtbl;                      // 0x00
    unsigned int nId;                       // 0x08
    IOwner_1414012D0* pOwner;               // 0x10
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, hands its id back to the owner
// through the owner's slot 8, then frees the object when asked to.
// 0x00000001414012D0
Object_1414012D0* sub_00000001414012D0(Object_1414012D0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014180B5F0;
    pObject->pOwner->Release(pObject->nId);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
