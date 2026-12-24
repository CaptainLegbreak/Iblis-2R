// Destroys the entries at 0x78 and frees their storage when owned, then drops the shared reference at 0x38.

#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct sub_0000000140BB3000_Entry { char a[0x128]; };
void sub_0000000140B903A0(sub_0000000140BB3000_Entry* pBegin, sub_0000000140BB3000_Entry* pEnd);   // 0x0000000140B903A0

class RefCount_0000000140B8BD50
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct sub_0000000140B8BD50_Obj
{
    char pad0[0x38];
    void* pShared;                                // 0x38
    RefCount_0000000140B8BD50* pRefCount;         // 0x40
    char pad48[0x78 - 0x48];
    sub_0000000140BB3000_Entry* pEntries;         // 0x78
    unsigned long long nCount;                    // 0x80
    long long nCapacity;                          // 0x88
};

// 0x0000000140B8BD50
void sub_0000000140B8BD50(sub_0000000140B8BD50_Obj* pThis)
{
    sub_0000000140B903A0(pThis->pEntries, pThis->pEntries + pThis->nCount);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pEntries = 0;
    }
    RefCount_0000000140B8BD50* pCount = pThis->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
}
