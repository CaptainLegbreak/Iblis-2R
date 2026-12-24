// iblis: eh:sc
// Scalar deleting destructor: closes the handle at 0x138 and lets go of its buffer.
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

struct FreeTable_140AAF860
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140AAF860
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140AAF860(Buffer_140AAF860* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140AAF860**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern const char g_0000000141689A88[];   // 0x0000000141689A88

struct Object_140AAF860
{
    const void* pVtbl;                      // 0x00
    Buffer_140AAF860 tBuffer;             // 0x08
    char unk0x20[0x118];
    void* hFile;                            // 0x138, -1 when there is none

    void Destroy() noexcept
    {
        pVtbl = g_0000000141689A88;
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
        Release_140AAF860(&tBuffer);
    }
};

// 0x0000000140AAF860
Object_140AAF860* sub_0000000140AAF860(Object_140AAF860* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
