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

struct Owner_1407DAC10;
void sub_00000001407DAC10(Owner_1407DAC10* pThis);   // 0x00000001407DAC10

struct SharedRef_14145B3E0
{
    void* pObject;                              // 0x00
    void* pRep;                                 // 0x08

    SharedRef_14145B3E0(SharedRef_14145B3E0&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
};

// A 0x38-byte element: a string and a shared reference {object, count block}.
struct Element_14145B3E0
{
    String_000000014005D040 tName;              // 0x00
    SharedRef_14145B3E0 tRef;                   // 0x28

    Element_14145B3E0(Element_14145B3E0&& o)
        : tName(static_cast<String_000000014005D040&&>(o.tName)), tRef(static_cast<SharedRef_14145B3E0&&>(o.tRef))
    {
    }
};

struct Array_14145B3E0
{
    Element_14145B3E0* pData;               // 0x00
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

// 0x000000014145B3E0
void sub_000000014145B3E0(Array_14145B3E0* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        Element_14145B3E0* pData = (Element_14145B3E0*)pAllocator->pVtbl->Alloc(pAllocator, nCapacity * sizeof(Element_14145B3E0), 16);
        Element_14145B3E0* pOut = pData;
        for (Element_14145B3E0* pOld = pArray->pData, *pEnd = pOld + pArray->nSize; pOld != pEnd; ++pOut, ++pOld)
            new (pOut) Element_14145B3E0(static_cast<Element_14145B3E0&&>(*pOld));
        Element_14145B3E0* pEnd = pArray->pData + pArray->nSize;
        for (Element_14145B3E0* pOld = pArray->pData; pOld != pEnd; ++pOld)
            sub_00000001407DAC10((Owner_1407DAC10*)pOld);
        if (pArray->nRaw >= 0)
        {
            Element_14145B3E0* pOld = pArray->pData;
            IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
            pFree->pVtbl->Free(pFree, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
