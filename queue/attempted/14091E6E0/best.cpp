#include <intrin.h>

#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long uint64_t;

struct RefCount_14090FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Handle_14090FB40
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0
};

struct Entry_140920B90
{
    uint64_t nKey;                          // 0x00
    Handle_14090FB40 tValue;                // 0x08
};
struct Array_140920B90
{
    Entry_140920B90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};
Entry_140920B90* sub_0000000140920B90(Array_140920B90* pArray, const uint64_t* pKey);   // 0x0000000140920B90

struct Table_14091E6E0
{
    char pad000[0x118];
    Array_140920B90 tEntries;               // 0x118

    void Find(const uint64_t nKey, Handle_14090FB40* pResult);
};

// Looks a key up in the sorted table and copies its handle out; an empty handle when the key is not there.
// 0x000000014091E6E0
void Table_14091E6E0::Find(const uint64_t nKey, Handle_14090FB40* pResult)
{
    Entry_140920B90* pEnd = tEntries.pData + tEntries.nCount;
    Entry_140920B90* pEntry = sub_0000000140920B90(&tEntries, &nKey);
    if (pEntry != pEnd && !(nKey < pEntry->nKey))
    {
        *pResult = pEntry->tValue;
        return;
    }
    pResult->pObject = nullptr;
    RefCount_14090FB40* pRep = (RefCount_14090FB40*)pResult->pControl;
    pResult->pControl = nullptr;
    if (pRep != nullptr)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
