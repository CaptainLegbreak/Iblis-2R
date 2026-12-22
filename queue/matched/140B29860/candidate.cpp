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

struct FreeTable_140B29860
{
    void* aSlots[4];
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);
};

struct Buffer_140B29860
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
inline void Release_140B29860(Buffer_140B29860* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void (*pfnFree)(IAllocator_415AEB00*, void*) = (*(FreeTable_140B29860**)pAllocator)->pfnFree;
        pfnFree(pAllocator, pMemory);
    }
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern const char g_0000000141776CE0[];   // 0x0000000141776CE0

struct Object_140B29860
{
    const void* pVtbl;                      // 0x00
    Buffer_140B29860 tBuffer;             // 0x08
    char unk0x20[0x118];
    void* hFile;                            // 0x138, -1 when there is none

    void Destroy() noexcept
    {
        pVtbl = g_0000000141776CE0;
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
        Release_140B29860(&tBuffer);
    }
};

// 0x0000000140B29860
Object_140B29860* sub_0000000140B29860(Object_140B29860* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
