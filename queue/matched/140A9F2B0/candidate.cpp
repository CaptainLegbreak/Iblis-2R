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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141689280[];   // 0x0000000141689280
struct Block_140A9F2B0
{
    IAllocator* pAllocator;
    void* pData;

    void Release() noexcept { pAllocator->Free(pData); }
};

struct Object_140A9F2B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[8];
    Block_140A9F2B0 tFirst;               // 0x10
    char unk0x20[8];
    Block_140A9F2B0 tSecond;              // 0x28
    char unk0x38[8];
    Block_140A9F2B0 tThird;               // 0x40
};

// 0x0000000140A9F2B0
Object_140A9F2B0* sub_0000000140A9F2B0(Object_140A9F2B0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141689280;
    pObject->tThird.Release();
    pObject->tSecond.Release();
    pObject->tFirst.Release();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
