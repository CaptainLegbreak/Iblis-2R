#include <new>
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1404BE1C0
{
    void* pOwner;                               // 0x00
    int* pData;                                 // 0x08
    unsigned long long nCount;                  // 0x10
    unsigned long long nCapacity : 63;          // 0x18
    unsigned long long bInline : 1;
    int aBuffer[10];                            // 0x20
    int n48;                                    // 0x48
    short w4C;                                  // 0x4C

    explicit Element_1404BE1C0(void* p) : pOwner(p), pData(aBuffer), nCount(0), nCapacity(10), bInline(1), n48(0), w4C(0) {}
};

struct Array_1404BE1C0
{
    Element_1404BE1C0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bInline : 1;
};
void sub_00000001404BE3F0(Array_1404BE1C0* pArray, Element_1404BE1C0* pData); // 0x1404BE3F0

// 0x1404BE1C0
Element_1404BE1C0* sub_00000001404BE1C0(Array_1404BE1C0* pArray, void* pOwner)
{
    if (pArray->nCount == pArray->nCapacity && pArray->nCapacity + 1 > pArray->nCapacity) {
        unsigned long long nNew = pArray->nCapacity + pArray->nCapacity / 2;
        if (nNew < pArray->nCapacity + 1)
            nNew = pArray->nCapacity + 1;
        pArray->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1404BE1C0* pData = static_cast<Element_1404BE1C0*>(pfnAlloc(pAllocator, nNew * sizeof(Element_1404BE1C0), 16));
        sub_00000001404BE3F0(pArray, pData);
        pArray->bInline = 0;
        pArray->pData = pData;
    }
    Element_1404BE1C0* pElement = new (&pArray->pData[pArray->nCount]) Element_1404BE1C0(pOwner);
    ++pArray->nCount;
    return pElement;
}
