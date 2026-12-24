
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

class Shared_140678620
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnknown08;
    long volatile nRefs;                    // 0x0C
};

struct Entry_140678620
{
    void* pKey;                             // 0x00
    Shared_140678620* pShared;              // 0x08
};

struct Array_140678620
{
    Entry_140678620* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};

// Destroys the array: drops each entry's reference, then frees owned storage.
// 0x0000000140678620
void sub_0000000140678620(Array_140678620* pThis)
{
    Entry_140678620* pEnd = pThis->pData + pThis->nCount;
    for (Entry_140678620* pEntry = pThis->pData; pEntry != pEnd; ++pEntry)
    {
        Shared_140678620* pShared = pEntry->pShared;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy();
        }
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = nullptr;
    }
}
