// iblis: std:c++17
#include <new>
#include <intrin.h>

struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Counted_14082D670
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};
void sub_000000014091E930(Counted_14082D670* pObject);   // 0x000000014091E930
// iblis: differs drops one reference to the object; the void declarations elsewhere leave out its argument

// A reference-counting pointer.
struct Ref_14082D670
{
    Counted_14082D670* pObject;             // 0x00

    Ref_14082D670(const Ref_14082D670& o) : pObject(o.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
    Ref_14082D670(Ref_14082D670&& o) : pObject(o.pObject)
    {
        o.pObject = nullptr;
    }
    ~Ref_14082D670()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_14082D670
{
    Ref_14082D670* pData;                   // 0x00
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
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            Ref_14082D670* pNewData = (Ref_14082D670*)pAllocator->pVtbl->Alloc(pAllocator, nNew * sizeof(Ref_14082D670), 16);
            Ref_14082D670* pOut = pNewData;
            for (Ref_14082D670* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOut, ++pOld)
                new (pOut) Ref_14082D670(static_cast<Ref_14082D670&&>(*pOld));
            for (Ref_14082D670* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOld)
                pOld->~Ref_14082D670();
            if (nRaw >= 0)
            {
                Ref_14082D670* pOldData = pData;
                IAllocator_415AEB00* pFree = sub_0000000140BB4BD0();
                pFree->pVtbl->Free(pFree, pOldData);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }

    void PushBack(const Ref_14082D670& tItem);
};

// Appends a copy of the reference; the item may be an element of this array.
// 0x000000014082D670
void Array_14082D670::PushBack(const Ref_14082D670& tItem)
{
    long long nIndex = &tItem - pData;
    if (nSize == nCapacity)
        Reserve(nSize + 1);
    new (pData + nSize) Ref_14082D670((unsigned long long)nIndex < nSize ? pData[nIndex] : tItem);
    ++nSize;
}
