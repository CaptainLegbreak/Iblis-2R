#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct RefCount_1407DD0B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Object_1407DD0B0
{
    void* pOwned;
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[0xb0];
    RefCount_1407DD0B0* pRef;
};

void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70

// 0x00000001407DD0B0
void sub_00000001407DD0B0_Destroy(Object_1407DD0B0* pObject)
{
    RefCount_1407DD0B0* pRef = pObject->pRef;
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
        sub_0000000140B3AC60()->Free(p);
    }
    if (pObject->pOwned)
        sub_00000001407DBB70(pObject->pOwned);
}
