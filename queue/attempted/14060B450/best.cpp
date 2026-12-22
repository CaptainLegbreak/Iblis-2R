typedef unsigned long long U64;

struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_14060B450
{
    char aData[0x6b0];
};
struct Vector_14060B450
{
    Element_14060B450* pBegin;              // 0x00
    Element_14060B450* pEnd;                // 0x08
    Element_14060B450* pCapacity;           // 0x10
};

void sub_00000001405A2830(Element_14060B450* pDest, const Element_14060B450* pSource);   // 0x00000001405A2830
// iblis: differs the element type is named for this unit; layout and call are the same
Element_14060B450* sub_000000014060BAC0(Element_14060B450* pDest, const Element_14060B450* pSource);   // 0x000000014060BAC0
// iblis: differs the string type is named for this unit; layout and call are the same
void sub_000000014060B1A0(Vector_14060B450* pVector, Element_14060B450* pNew, U64 nSize, U64 nCapacity);   // 0x000000014060B1A0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

// 0x000000014060B450
Element_14060B450* sub_000000014060B450(Vector_14060B450* pThis, Element_14060B450* pWhere, Element_14060B450* pValue)
{
    Element_14060B450* const pOldFirst = pThis->pBegin;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pThis->pEnd - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pThis->pCapacity - pOldFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_1406DC3E0* pAllocator = sub_00000001406DC3E0();
    void* (*pfnAllocate)(IAllocator_1406DC3E0*, U64, U64) = (void* (*)(IAllocator_1406DC3E0*, U64, U64))(*(void***)pAllocator)[1];
    Element_14060B450* const pNew = (Element_14060B450*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_14060B450), 0x10);
    Element_14060B450* const pNewRecord = pNew + nWhereOff;
    sub_00000001405A2830(pNewRecord, pValue);
    if (pWhere == pThis->pEnd)
    {
        Element_14060B450* pDest = pNew;
        for (Element_14060B450* p = pThis->pBegin, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_000000014060BAC0(pDest, p);
    }
    else
    {
        Element_14060B450* pDest = pNew;
        for (Element_14060B450* p = pThis->pBegin; p != pWhere; ++pDest, ++p)
            sub_00000001405A2830(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_14060B450* p = pWhere, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_00000001405A2830(pDest, p);
    }
    sub_000000014060B1A0(pThis, pNew, nNewSize, nNewCapacity);
    return pNewRecord;
}
