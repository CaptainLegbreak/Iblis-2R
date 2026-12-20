extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

#pragma pack(push, 4)
struct Object_00000001410F4E20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)

void sub_00000001411765B0(Object_00000001410F4E20* pThis, const Object_00000001410F4E20* pOther);   // 0x00000001411765B0

struct Element_1410F3A00
{
    Object_00000001410F4E20 tObject;        // 0x00
    char unk0x24[0x28 - 0x24];
};

__forceinline void CopyElement_1410F3A00(Element_1410F3A00* pTo, const Element_1410F3A00* pFrom)
{
    Object_00000001410F4E20* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    *(volatile int*)&pObject->nCount = 0;
    sub_00000001411765B0(pObject, &pFrom->tObject);
}

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// Non-original observed allocator function-table ABI.
struct AllocateTable_1410F3A00
{
    void* pSlot0;
    void* (*Allocate)(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct Allocator_1410F3A00
{
    AllocateTable_1410F3A00* pTable;
};

struct Range_1410F3A00
{
    const Element_1410F3A00* pBegin;
    const Element_1410F3A00* pEnd;
};

struct Array_1410F3A00
{
    Element_1410F3A00* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// Builds an array holding a copy of every message in the range.
// 0x00000001410F3A00
Array_1410F3A00* sub_00000001410F3A00(Array_1410F3A00* pArray, const Range_1410F3A00* pRange)
{
    const Element_1410F3A00* pEnd = pRange->pEnd;
    const Element_1410F3A00* pSource = pRange->pBegin;
    pArray->pData = 0;
    pArray->nSize = 0;
    pArray->nCapacity = 0;
    unsigned long long nCount = pEnd - pSource;
    Allocator_1410F3A00* pAllocator = (Allocator_1410F3A00*)sub_0000000140BB4BD0();
    void* (*pfnAllocate)(void*, unsigned long long, unsigned long long) = pAllocator->pTable->Allocate;
    Element_1410F3A00* pOut = (Element_1410F3A00*)pfnAllocate(pAllocator, nCount * sizeof(Element_1410F3A00), 16);
    pArray->pData = pOut;
    pArray->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    for (; pSource != pEnd; ++pSource, ++pOut)
        CopyElement_1410F3A00(pOut, pSource);
    pArray->nSize = nCount;
    return pArray;
}
