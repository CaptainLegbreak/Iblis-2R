// iblis: eh:sc
// Scalar deleting destructor: lets go of its buffer.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct Buffer_140AAFB70
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140AAFB70(Buffer_140AAFB70* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

extern const char g_0000000141689AE0[];   // 0x0000000141689AE0

struct Object_140AAFB70
{
    const void* pVtbl;                      // 0x00
    Buffer_140AAFB70 tBuffer;             // 0x08
};

// 0x0000000140AAFB70
Object_140AAFB70* sub_0000000140AAFB70(Object_140AAFB70* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141689AE0;
    Release_140AAFB70(&pObject->tBuffer);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
