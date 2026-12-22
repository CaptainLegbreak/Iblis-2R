// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

#include <new>

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);
};

struct Owner_14084BD50;
void sub_000000014084BD50(Owner_14084BD50* pThis);   // 0x000000014084BD50

struct SharedRef_1414E9A10
{
    void* pObject;                              // 0x00
    void* pRep;                                 // 0x08

    SharedRef_1414E9A10(SharedRef_1414E9A10&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
};

// A 0x38-byte element: a string and a shared reference {object, count block}.
struct Element_1414E9A10
{
    String_000000014005D060 tName;              // 0x00
    SharedRef_1414E9A10 tRef;                   // 0x28

    Element_1414E9A10(Element_1414E9A10&& o)
        : tName(static_cast<String_000000014005D060&&>(o.tName)), tRef(static_cast<SharedRef_1414E9A10&&>(o.tRef))
    {
    }
};

struct Array_1414E9A10
{
    Element_1414E9A10* pData;               // 0x00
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

// 0x00000001414E9A10
void sub_00000001414E9A10(Array_1414E9A10* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        Element_1414E9A10* pData = (Element_1414E9A10*)pAllocator->pVtbl->Alloc(pAllocator, nCapacity * sizeof(Element_1414E9A10), 16);
        Element_1414E9A10* pOut = pData;
        for (Element_1414E9A10* pOld = pArray->pData, *pEnd = pOld + pArray->nSize; pOld != pEnd; ++pOut, ++pOld)
            new (pOut) Element_1414E9A10(static_cast<Element_1414E9A10&&>(*pOld));
        Element_1414E9A10* pEnd = pArray->pData + pArray->nSize;
        for (Element_1414E9A10* pOld = pArray->pData; pOld != pEnd; ++pOld)
            sub_000000014084BD50((Owner_14084BD50*)pOld);
        if (pArray->nRaw >= 0)
        {
            Element_1414E9A10* pOld = pArray->pData;
            IAllocator_415AEB00* pFree = sub_0000000140BB4BD0();
            pFree->pVtbl->Free(pFree, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
