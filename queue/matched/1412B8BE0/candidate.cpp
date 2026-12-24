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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1412B8BE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

inline void FreeMemory_1412B8BE0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

// A buffer whose capacity is negative when it does not own its storage.
struct Buffer_1412B8BE0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
            FreeMemory_1412B8BE0(pData);
    }
};

struct Optional_1412B8BE0
{
    Buffer_1412B8BE0 tValue;                // 0x00
    char pad18[0x10];
    bool bHasValue;                         // 0x28

    void Reset()
    {
        if (bHasValue)
            tValue.Release();
        bHasValue = false;
    }
};

struct Object_1412B8BE0
{
    Buffer_1412B8BE0 tBuffer;               // 0x00
    char pad18[0x10];
    void* pObject;                          // 0x28
    RefCount_1412B8BE0* pRef;               // 0x30
    char pad38[8];
    Optional_1412B8BE0 tOptional;           // 0x40
    char pad70[0x08];
    bool b78;                               // 0x78
};

// Releases the object's buffers and its shared reference.
// 0x1412B8BE0
void sub_00000001412B8BE0(Object_1412B8BE0* pThis)
{
    pThis->b78 = false;
    pThis->tOptional.Reset();
    RefCount_1412B8BE0* pRef = pThis->pRef;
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
