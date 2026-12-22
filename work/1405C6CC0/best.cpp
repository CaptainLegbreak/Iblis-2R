struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405C6CC0
{
    char aData[0x6a0];
};
struct Vector_1405C6CC0
{
    Element_1405C6CC0* pBegin;              // 0x00
    Element_1405C6CC0* pEnd;                // 0x08
    Element_1405C6CC0* pCapacity;           // 0x10
};

void sub_00000001405C6B50(void* pAllocator, Element_1405C6CC0* pDest, const Element_1405C6CC0* pSrc);   // 0x00000001405C6B50
void sub_00000001405974B0(Element_1405C6CC0* pFirst, Element_1405C6CC0* pLast);   // 0x00000001405974B0
void sub_00000001405D12F0(Vector_1405C6CC0* pThis, Element_1405C6CC0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405D12F0
Element_1405C6CC0* sub_00000001405D1380(void* pAllocator, Element_1405C6CC0* pFirst, Element_1405C6CC0* pLast, Element_1405C6CC0* pDest);   // 0x00000001405D1380
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x00000001405C6CC0
Element_1405C6CC0* sub_00000001405C6CC0(Vector_1405C6CC0* pThis, Element_1405C6CC0* pPos, const Element_1405C6CC0* pValue)
{
    Element_1405C6CC0* pBegin = pThis->pBegin;
    long long nPos = pPos - pBegin;
    long long nSize = pThis->pEnd - pBegin;
    if ((unsigned long long)nSize == 0xffffffffull)
        sub_00000001401B4B70();
    unsigned long long nNewSize = (unsigned long long)nSize + 1;
    long long nOldCapacity = pThis->pCapacity - pBegin;
    unsigned long long nCapacity = (unsigned long long)nOldCapacity;
    unsigned long long nNewCapacity = 0xffffffffull;
    if (nCapacity <= 0xffffffffull - (nCapacity >> 1))
    {
        nNewCapacity = nCapacity + (nCapacity >> 1);
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_1406DC3E0* allocator = sub_00000001406DC3E0();
    auto allocate = (*(void*(***)(IAllocator_1406DC3E0*, unsigned long long, unsigned long long))allocator)[1];
    Element_1405C6CC0* pNew = (Element_1405C6CC0*)allocate(allocator, nNewCapacity * sizeof(Element_1405C6CC0), 8);
    Element_1405C6CC0* pSlot = pNew + nPos;
    sub_00000001405C6B50(nullptr, pSlot, pValue);
    Element_1405C6CC0* pEnd = pThis->pEnd;
    Element_1405C6CC0* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_1405C6CC0* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_00000001405C6B50(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_00000001405974B0(pDest, pDest);
    }
    else
    {
        sub_00000001405D1380(nullptr, pOld, pPos, pNew);
        sub_00000001405D1380(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_00000001405D12F0(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
