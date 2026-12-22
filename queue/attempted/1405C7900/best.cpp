struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405C7900
{
    char aData[0x70];
};
struct Vector_1405C7900
{
    Element_1405C7900* pBegin;              // 0x00
    Element_1405C7900* pEnd;                // 0x08
    Element_1405C7900* pCapacity;           // 0x10
};

void sub_00000001405C77F0(void* pAllocator, Element_1405C7900* pDest, const Element_1405C7900* pSrc);   // 0x00000001405C77F0
void sub_00000001405971E0(Element_1405C7900* pFirst, Element_1405C7900* pLast);   // 0x00000001405971E0
void sub_00000001405D0DD0(Vector_1405C7900* pThis, Element_1405C7900* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405D0DD0
Element_1405C7900* sub_00000001405D0E60(void* pAllocator, Element_1405C7900* pFirst, Element_1405C7900* pLast, Element_1405C7900* pDest);   // 0x00000001405D0E60
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x00000001405C7900
Element_1405C7900* sub_00000001405C7900(Vector_1405C7900* pThis, Element_1405C7900* pPos, const Element_1405C7900* pValue)
{
    Element_1405C7900* pBegin = pThis->pBegin;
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
    Element_1405C7900* pNew = (Element_1405C7900*)allocate(allocator, nNewCapacity * sizeof(Element_1405C7900), 8);
    Element_1405C7900* pSlot = pNew + nPos;
    sub_00000001405C77F0(nullptr, pSlot, pValue);
    Element_1405C7900* pEnd = pThis->pEnd;
    Element_1405C7900* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_1405C7900* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_00000001405C77F0(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_00000001405971E0(pDest, pDest);
    }
    else
    {
        sub_00000001405D0E60(nullptr, pOld, pPos, pNew);
        sub_00000001405D0E60(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_00000001405D0DD0(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
