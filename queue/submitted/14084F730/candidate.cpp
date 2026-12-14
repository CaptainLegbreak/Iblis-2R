extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct RefCount_14084F730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_14084F730
{
    char* pData;                   // 0x00
    long long nSize;               // 0x08
    long long nCapacity;           // 0x10
    unsigned char pad18[0xC8 - 0x18];
    RefCount_14084F730* pRep;      // 0xC8
    unsigned char padD0[0xD8 - 0xD0];
    void* pChild;                  // 0xD8
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014084CCB0(void* pChild);   // 0x000000014084CCB0

// 0x000000014084F730
void sub_000000014084F730(Object_14084F730* pThis)
{
    if (pThis->pChild)
        sub_000000014084CCB0(pThis->pChild);
    RefCount_14084F730* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
    if (pThis->nCapacity >= 0)
    {
        char* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
