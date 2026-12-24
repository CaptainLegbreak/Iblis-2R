// iblis: std:c++17
#include <new>
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Counted_14052F810
{
    char unk0x00[0xE38];
    volatile long nRefCount;                // 0xE38
};
struct D2Inner14052D5E0Strc;
void sub_000000014052D5E0(D2Inner14052D5E0Strc** ppInner);   // 0x000000014052D5E0

// A reference-counting pointer.
struct Ref_14052F810
{
    Counted_14052F810* pObject;             // 0x00

    Ref_14052F810(const Ref_14052F810& o) : pObject(o.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
    Ref_14052F810(Ref_14052F810&& o) : pObject(o.pObject)
    {
        o.pObject = nullptr;
    }
    ~Ref_14052F810()
    {
        sub_000000014052D5E0(reinterpret_cast<D2Inner14052D5E0Strc**>(&pObject));
    }
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_14052F810
{
    Ref_14052F810* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nRaw;                     // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            Ref_14052F810* pNewData = (Ref_14052F810*)pAllocator->Alloc(nNew * sizeof(Ref_14052F810), 16);
            Ref_14052F810* pOut = pNewData;
            for (Ref_14052F810* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOut, ++pOld)
                new (pOut) Ref_14052F810(static_cast<Ref_14052F810&&>(*pOld));
            for (Ref_14052F810* pEnd = pData + nSize, *pOld = pData; pOld != pEnd; ++pOld)
                pOld->~Ref_14052F810();
            if (nRaw >= 0)
            {
                Ref_14052F810* pOldData = pData;
                IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
                pFree->Free(pOldData);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }

    void PushBack(const Ref_14052F810& tItem);
};

// Appends a copy of the reference; the item may be an element of this array.
// 0x000000014052F810
void Array_14052F810::PushBack(const Ref_14052F810& tItem)
{
    long long nIndex = &tItem - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Ref_14052F810* pNew = pData + nSize;
    if ((unsigned long long)nIndex < nSize)
        new (pNew) Ref_14052F810(pData[nIndex]);
    else
        new (pNew) Ref_14052F810(tItem);
    ++nSize;
}
