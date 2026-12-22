// iblis: eh:sc
// Scalar deleting destructor: three blocks, each given back to the allocator kept beside it.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417765B0[];   // 0x00000001417765B0
struct Block_140B19040
{
    IAllocator* pAllocator;
    void* pData;

    void Release() noexcept { pAllocator->Free(pData); }
};

struct Object_140B19040
{
    const void* pVtbl;                      // 0x00
    char unk0x08[8];
    Block_140B19040 tFirst;               // 0x10
    char unk0x20[8];
    Block_140B19040 tSecond;              // 0x28
    char unk0x38[8];
    Block_140B19040 tThird;               // 0x40
};

// 0x0000000140B19040
Object_140B19040* sub_0000000140B19040(Object_140B19040* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001417765B0;
    pObject->tThird.Release();
    pObject->tSecond.Release();
    pObject->tFirst.Release();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
