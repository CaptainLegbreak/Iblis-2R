typedef unsigned long long U64;

struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408C44D0
{
    char aData[0x250];
};
struct Vector_1408C44D0
{
    Element_1408C44D0* pBegin;              // 0x00
    Element_1408C44D0* pEnd;                // 0x08
    Element_1408C44D0* pCapacity;           // 0x10
};

void sub_00000001408B72A0(Element_1408C44D0* pDest, const Element_1408C44D0* pSource);   // 0x00000001408B72A0
// iblis: differs the element type is named for this unit; layout and call are the same
Element_1408C44D0* sub_00000001408C5840(Element_1408C44D0* pDest, const Element_1408C44D0* pSource);   // 0x00000001408C5840
// iblis: differs the string type is named for this unit; layout and call are the same
void sub_00000001408B7D40(Vector_1408C44D0* pVector, Element_1408C44D0* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408B7D40
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

// 0x00000001408C44D0
Element_1408C44D0* sub_00000001408C44D0(Vector_1408C44D0* pThis, Element_1408C44D0* pWhere, Element_1408C44D0* pValue)
{
    Element_1408C44D0* const pOldFirst = pThis->pBegin;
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
    Element_1408C44D0* const pNew = (Element_1408C44D0*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1408C44D0), 8);
    Element_1408C44D0* const pNewRecord = pNew + nWhereOff;
    sub_00000001408B72A0(pNewRecord, pValue);
    if (pWhere == pThis->pEnd)
    {
        Element_1408C44D0* pDest = pNew;
        for (Element_1408C44D0* p = pThis->pBegin, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_00000001408C5840(pDest, p);
    }
    else
    {
        Element_1408C44D0* pDest = pNew;
        for (Element_1408C44D0* p = pThis->pBegin; p != pWhere; ++pDest, ++p)
            sub_00000001408B72A0(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1408C44D0* p = pWhere, *pEndOld = pThis->pEnd; p != pEndOld; ++pDest, ++p)
            sub_00000001408B72A0(pDest, p);
    }
    sub_00000001408B7D40(pThis, pNew, nNewSize, nNewCapacity);
    return pNewRecord;
}
