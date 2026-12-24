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

struct FreeTable_140AA12E0
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140AA12E0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140AA12E0(Buffer_140AA12E0* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140AA12E0**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

void sub_0000000140AB3710(void* pHandle);   // 0x0000000140AB3710

struct Object_140AA12E0
{
    void* pHandle;                          // 0x00
    Buffer_140AA12E0 tBuffer;             // 0x08

    void Destroy() noexcept
    {
        sub_0000000140AB3710(pHandle);
        pHandle = nullptr;
        Release_140AA12E0(&tBuffer);
    }
};

// 0x0000000140AA12E0
void sub_0000000140AA12E0(void* pUnused, Object_140AA12E0* pObject)
{
    if (pObject)
    {
        pObject->Destroy();
        GetAllocator()->Free(pObject);
    }
}
