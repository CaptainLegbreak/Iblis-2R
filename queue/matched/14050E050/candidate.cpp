// 0x000000014050E050: drops the object's reference to the shared item at 0xD0 (the last reference releases it),
// clears the flag at 0xC2 and frees the two owned buffers at 0x68 and 0x08 (a negative capacity marks storage
// that is not owned).

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

struct Shared_14050E050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnk08;
    long nRefCount;                         // 0x0C
};

struct Buffer_14050E050
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14050E050
{
    void* pVtbl;                            // 0x00
    Buffer_14050E050 tFirst;                // 0x08
    char aUnk20[0x68 - 0x20];
    Buffer_14050E050 tSecond;               // 0x68
    char aUnk80[0xC2 - 0x80];
    bool bActive;                           // 0xC2
    char aUnkC3[0xD0 - 0xC3];
    Shared_14050E050* pShared;              // 0xD0
};

// 0x000000014050E050
void sub_000000014050E050(Object_14050E050* pThis)
{
    Shared_14050E050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        pShared->Release();
    pThis->bActive = false;
    pThis->tSecond.Free();
    pThis->tFirst.Free();
}
