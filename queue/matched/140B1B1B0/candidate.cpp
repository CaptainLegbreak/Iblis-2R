// iblis: eh:sc
// Deletes a reader: its handle, its buffer, then its memory.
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

struct FreeTable_140B1B1B0
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140B1B1B0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140B1B1B0(Buffer_140B1B1B0* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140B1B1B0**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

void sub_0000000140B2D7B0(void* pHandle);   // 0x0000000140B2D7B0

struct Object_140B1B1B0
{
    void* pHandle;                          // 0x00
    Buffer_140B1B1B0 tBuffer;             // 0x08

    void Destroy() noexcept
    {
        sub_0000000140B2D7B0(pHandle);
        pHandle = nullptr;
        Release_140B1B1B0(&tBuffer);
    }
};

// 0x0000000140B1B1B0
void sub_0000000140B1B1B0(void* pUnused, Object_140B1B1B0* pObject)
{
    if (pObject)
    {
        pObject->Destroy();
        GetAllocator()->Free(pObject);
    }
}
