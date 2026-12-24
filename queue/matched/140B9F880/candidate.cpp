// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

#include <new>

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);
};

// A 0x58-byte element: a key and two strings, moved member by member.
struct Element_140B9F880
{
    int nKey;                                   // 0x00
    String_000000014005D040 tName;              // 0x08
    String_000000014005D040 tValue;             // 0x30

    Element_140B9F880(Element_140B9F880&& o)
        : nKey(o.nKey), tName(static_cast<String_000000014005D040&&>(o.tName)), tValue(static_cast<String_000000014005D040&&>(o.tValue))
    {
    }
};
void sub_00000001402C4BD0(Element_140B9F880* pFirst, Element_140B9F880* pLast);   // 0x00000001402C4BD0
// iblis: differs destroys a range of these elements; the tree names it from another view of the same entry

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct Array_140B9F880
{
    Element_140B9F880* pData;               // 0x00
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
};

// Grows the storage to at least the requested count (by half again, or exactly the request when that is more),
// moves the elements over, destroys the old ones and frees the old storage when the array owned it.
// 0x0000000140B9F880
void sub_0000000140B9F880(Array_140B9F880* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        Element_140B9F880* pData = (Element_140B9F880*)pAllocator->pVtbl->Alloc(pAllocator, nCapacity * sizeof(Element_140B9F880), 16);
        Element_140B9F880* pOut = pData;
        for (Element_140B9F880* pOld = pArray->pData, *pEnd = pOld + pArray->nSize; pOld != pEnd; ++pOut, ++pOld)
            new (pOut) Element_140B9F880(static_cast<Element_140B9F880&&>(*pOld));
        sub_00000001402C4BD0(pArray->pData, pArray->pData + pArray->nSize);
        if (pArray->nRaw >= 0)
        {
            Element_140B9F880* pOld = pArray->pData;
            IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
            pFree->pVtbl->Free(pFree, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
