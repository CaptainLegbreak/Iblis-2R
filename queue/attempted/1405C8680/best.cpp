struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405C8680
{
    char aData[0x68];
};
struct Vector_1405C8680
{
    Element_1405C8680* pBegin;              // 0x00
    Element_1405C8680* pEnd;                // 0x08
    Element_1405C8680* pCapacity;           // 0x10
};

void sub_00000001405C8590(void* pAllocator, Element_1405C8680* pDest, const Element_1405C8680* pSrc);   // 0x00000001405C8590
void sub_0000000140597430(Element_1405C8680* pFirst, Element_1405C8680* pLast);   // 0x0000000140597430
void sub_00000001405D11B0(Vector_1405C8680* pThis, Element_1405C8680* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405D11B0
Element_1405C8680* sub_00000001405D1240(void* pAllocator, Element_1405C8680* pFirst, Element_1405C8680* pLast, Element_1405C8680* pDest);   // 0x00000001405D1240
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x00000001405C8680
Element_1405C8680* sub_00000001405C8680(Vector_1405C8680* pThis, Element_1405C8680* pPos, const Element_1405C8680* pValue)
{
    Element_1405C8680* pBegin = pThis->pBegin;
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
    Element_1405C8680* pNew = (Element_1405C8680*)allocate(allocator, nNewCapacity * sizeof(Element_1405C8680), 8);
    Element_1405C8680* pSlot = pNew + nPos;
    sub_00000001405C8590(nullptr, pSlot, pValue);
    Element_1405C8680* pEnd = pThis->pEnd;
    Element_1405C8680* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_1405C8680* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_00000001405C8590(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_0000000140597430(pDest, pDest);
    }
    else
    {
        sub_00000001405D1240(nullptr, pOld, pPos, pNew);
        sub_00000001405D1240(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_00000001405D11B0(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
