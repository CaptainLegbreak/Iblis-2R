typedef unsigned long long U64;

struct IAllocator_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140852590
{
    char aData[0x58];
};
struct Vector_140852590
{
    Element_140852590* pBegin;              // 0x00
    Element_140852590* pEnd;                // 0x08
    Element_140852590* pCapacity;           // 0x10
};

void sub_00000001404B0A80(Element_140852590* pDest, const Element_140852590* pSource);   // 0x00000001404B0A80
// iblis: differs the element type is named for this unit; layout and call are the same
Element_140852590* sub_00000001401F2B60(Element_140852590* pDest, const Element_140852590* pSource);   // 0x00000001401F2B60
// iblis: differs the string type is named for this unit; layout and call are the same
void sub_0000000140846650(Vector_140852590* pVector, Element_140852590* pNew, U64 nSize, U64 nCapacity);   // 0x0000000140846650
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

// 0x0000000140852590
Element_140852590* sub_0000000140852590(Vector_140852590* pThis, Element_140852590* pWhere, Element_140852590* pValue)
{
    Element_140852590* const pOldFirst = pThis->pBegin;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pThis->pEnd - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_0000000140177220();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pThis->pCapacity - pOldFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_14066C7B0* pAllocator = sub_000000014066C7B0();
    void* (*pfnAllocate)(IAllocator_14066C7B0*, U64, U64) = (void* (*)(IAllocator_14066C7B0*, U64, U64))(*(void***)pAllocator)[1];
    Element_140852590* const pNew = (Element_140852590*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140852590), 8);
    Element_140852590* const pNewRecord = pNew + nWhereOff;
    sub_00000001404B0A80(pNewRecord, pValue);
    if (pWhere == pThis->pEnd)
    {
        Element_140852590* pDest = pNew;
        for (Element_140852590* p = pThis->pBegin, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_00000001401F2B60(pDest, p);
    }
    else
    {
        Element_140852590* pDest = pNew;
        for (Element_140852590* p = pThis->pBegin; p != pWhere; ++pDest, ++p)
            sub_00000001404B0A80(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140852590* p = pWhere, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_00000001404B0A80(pDest, p);
    }
    sub_0000000140846650(pThis, pNew, nNewSize, nNewCapacity);
    return pNewRecord;
}
