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

struct Counted_1407BC530
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};
void Release(Counted_1407BC530* pObject);   // 0x00000001408AD340
// iblis: differs drops one reference to the object; the void declarations elsewhere leave out its argument

// A reference-counting pointer.
struct Ref_1407BC530
{
    Counted_1407BC530* pObject;             // 0x00

    Ref_1407BC530(const Ref_1407BC530& o) : pObject(o.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
    Ref_1407BC530(Ref_1407BC530&& o) : pObject(o.pObject)
    {
        o.pObject = nullptr;
    }
    ~Ref_1407BC530()
    {
        if (pObject)
            Release(pObject);
    }
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_1407BC530
{
    Ref_1407BC530* pData;                   // 0x00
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
            Ref_1407BC530* pNewData = (Ref_1407BC530*)pAllocator->Alloc(nNew * sizeof(Ref_1407BC530), 16);
            Ref_1407BC530* pOut = pNewData;
            for (Ref_1407BC530* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOut, ++pOld)
                new (pOut) Ref_1407BC530(static_cast<Ref_1407BC530&&>(*pOld));
            for (Ref_1407BC530* pEnd = pData + nSize, *pOld = pData; pOld != pEnd; ++pOld)
                pOld->~Ref_1407BC530();
            if (nRaw >= 0)
            {
                Ref_1407BC530* pOldData = pData;
                IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
                pFree->Free(pOldData);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }

    void PushBack(const Ref_1407BC530& tItem);
};

// Appends a copy of the reference; the item may be an element of this array.
// 0x00000001407BC530
void Array_1407BC530::PushBack(const Ref_1407BC530& tItem)
{
    long long nIndex = &tItem - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Ref_1407BC530* pNew = pData + nSize;
    if ((unsigned long long)nIndex < nSize)
        new (pNew) Ref_1407BC530(pData[nIndex]);
    else
        new (pNew) Ref_1407BC530(tItem);
    ++nSize;
}
