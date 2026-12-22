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
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Counted_14059E140
{
    char unk0x00[0xE38];
    volatile long nRefCount;                // 0xE38
};
struct D2Inner14059BF10Strc;
void sub_000000014059BF10(D2Inner14059BF10Strc** ppInner);   // 0x000000014059BF10

// A reference-counting pointer.
struct Ref_14059E140
{
    Counted_14059E140* pObject;             // 0x00

    Ref_14059E140(const Ref_14059E140& o) : pObject(o.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
    Ref_14059E140(Ref_14059E140&& o) : pObject(o.pObject)
    {
        o.pObject = nullptr;
    }
    ~Ref_14059E140()
    {
        sub_000000014059BF10(reinterpret_cast<D2Inner14059BF10Strc**>(&pObject));
    }
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_14059E140
{
    Ref_14059E140* pData;                   // 0x00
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
            Ref_14059E140* pNewData = (Ref_14059E140*)pAllocator->Alloc(nNew * sizeof(Ref_14059E140), 16);
            Ref_14059E140* pOut = pNewData;
            for (Ref_14059E140* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOut, ++pOld)
                new (pOut) Ref_14059E140(static_cast<Ref_14059E140&&>(*pOld));
            for (Ref_14059E140* pEnd = pData + nSize, *pOld = pData; pOld != pEnd; ++pOld)
                pOld->~Ref_14059E140();
            if (nRaw >= 0)
            {
                Ref_14059E140* pOldData = pData;
                IAllocator_415AEB00* pFree = sub_0000000140BB4BD0();
                pFree->Free(pOldData);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }

    void PushBack(const Ref_14059E140& tItem);
};

// Appends a copy of the reference; the item may be an element of this array.
// 0x000000014059E140
void Array_14059E140::PushBack(const Ref_14059E140& tItem)
{
    long long nIndex = &tItem - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Ref_14059E140* pNew = pData + nSize;
    if ((unsigned long long)nIndex < nSize)
        new (pNew) Ref_14059E140(pData[nIndex]);
    else
        new (pNew) Ref_14059E140(tItem);
    ++nSize;
}
