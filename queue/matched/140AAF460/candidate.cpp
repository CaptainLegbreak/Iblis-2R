// iblis: eh:sc
// Scalar deleting destructor: closes what it holds at 0x138 and lets go of its buffer.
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

struct Buffer_140AAF460
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140AAF460(Buffer_140AAF460* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

extern const char g_0000000141689A30[];   // 0x0000000141689A30
void sub_0000000140AA5FB0(void* pHandle) noexcept;   // 0x0000000140AA5FB0

struct Object_140AAF460
{
    const void* pVtbl;                      // 0x00
    Buffer_140AAF460 tBuffer;             // 0x08
    char unk0x20[0x118];
    void* pHandle;                          // 0x138
};

// 0x0000000140AAF460
Object_140AAF460* sub_0000000140AAF460(Object_140AAF460* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141689A30;
    sub_0000000140AA5FB0(pObject->pHandle);
    Release_140AAF460(&pObject->tBuffer);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
