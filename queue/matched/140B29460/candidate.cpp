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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct Buffer_140B29460
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140B29460(Buffer_140B29460* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

extern const char g_0000000141776C30[];   // 0x0000000141776C30
void sub_0000000140B1FE80(void* pHandle) noexcept;   // 0x0000000140B1FE80

struct Object_140B29460
{
    const void* pVtbl;                      // 0x00
    Buffer_140B29460 tBuffer;             // 0x08
    char unk0x20[0x118];
    void* pHandle;                          // 0x138
};

// 0x0000000140B29460
Object_140B29460* sub_0000000140B29460(Object_140B29460* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141776C30;
    sub_0000000140B1FE80(pObject->pHandle);
    Release_140B29460(&pObject->tBuffer);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
