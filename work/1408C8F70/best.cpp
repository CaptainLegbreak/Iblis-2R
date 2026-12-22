struct IAllocator_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408C8F70
{
    char aData[0x290];
};
struct Vector_1408C8F70
{
    Element_1408C8F70* pBegin;              // 0x00
    Element_1408C8F70* pEnd;                // 0x08
    Element_1408C8F70* pCapacity;           // 0x10
};

void sub_00000001408C55B0(void* pAllocator, Element_1408C8F70* pDest, const Element_1408C8F70* pSrc);   // 0x00000001408C55B0
void sub_00000001405B70D0(Element_1408C8F70* pFirst, Element_1408C8F70* pLast);   // 0x00000001405B70D0
void sub_00000001408B8160(Vector_1408C8F70* pThis, Element_1408C8F70* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B8160
Element_1408C8F70* sub_00000001408C9850(void* pAllocator, Element_1408C8F70* pFirst, Element_1408C8F70* pLast, Element_1408C8F70* pDest);   // 0x00000001408C9850
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x00000001408C8F70
Element_1408C8F70* sub_00000001408C8F70(Vector_1408C8F70* pThis, Element_1408C8F70* pPos, const Element_1408C8F70* pValue)
{
    Element_1408C8F70* pBegin = pThis->pBegin;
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
    Element_1408C8F70* pNew = (Element_1408C8F70*)allocate(allocator, nNewCapacity * sizeof(Element_1408C8F70), 8);
    Element_1408C8F70* pSlot = pNew + nPos;
    sub_00000001408C55B0(nullptr, pSlot, pValue);
    Element_1408C8F70* pEnd = pThis->pEnd;
    Element_1408C8F70* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_1408C8F70* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_00000001408C55B0(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_00000001405B70D0(pDest, pDest);
    }
    else
    {
        sub_00000001408C9850(nullptr, pOld, pPos, pNew);
        sub_00000001408C9850(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_00000001408B8160(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
