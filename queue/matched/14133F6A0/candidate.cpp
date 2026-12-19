extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_14133F6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

inline void FreeMemory_14133F6A0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

// A buffer whose capacity is negative when it does not own its storage.
struct Buffer_14133F6A0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
            FreeMemory_14133F6A0(pData);
    }
};

struct Optional_14133F6A0
{
    Buffer_14133F6A0 tValue;                // 0x00
    char pad18[0x10];
    bool bHasValue;                         // 0x28

    void Reset()
    {
        if (bHasValue)
            tValue.Release();
        bHasValue = false;
    }
};

struct Object_14133F6A0
{
    Buffer_14133F6A0 tBuffer;               // 0x00
    char pad18[0x10];
    void* pObject;                          // 0x28
    RefCount_14133F6A0* pRef;               // 0x30
    char pad38[8];
    Optional_14133F6A0 tOptional;           // 0x40
    char pad70[0x08];
    bool b78;                               // 0x78
};

// Releases the object's buffers and its shared reference.
// 0x14133F6A0
void sub_000000014133F6A0(Object_14133F6A0* pThis)
{
    pThis->b78 = false;
    pThis->tOptional.Reset();
    RefCount_14133F6A0* pRef = pThis->pRef;
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRef->DeleteThis();
        }
    }
    pThis->tBuffer.Release();
}
