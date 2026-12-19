struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14084E1F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Object_14084E1F0
{
    void* pOwned;
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[0xb0];
    RefCount_14084E1F0* pRef;
};

void sub_000000014084CCB0(void* pData);   // 0x000000014084CCB0

// 0x000000014084E1F0
void sub_000000014084E1F0_Destroy(Object_14084E1F0* pObject)
{
    RefCount_14084E1F0* pRef = pObject->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }
    if (pObject->nCapacity >= 0)
    {
        void* p = pObject->pData;
        sub_0000000140BB4BD0()->Free(p);
    }
    if (pObject->pOwned)
        sub_000000014084CCB0(pObject->pOwned);
}
