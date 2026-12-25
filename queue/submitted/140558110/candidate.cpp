struct IAllocator_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs the same object, seen through the types this unit names

struct Element_140558110
{
    char aData[0x6a0];
};
struct Vector_140558110
{
    Element_140558110* pBegin;              // 0x00
    Element_140558110* pEnd;                // 0x08
    Element_140558110* pCapacity;           // 0x10
};

void sub_0000000140557FA0(void* pAllocator, Element_140558110* pDest, const Element_140558110* pSrc);   // 0x0000000140557FA0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140528B80(Element_140558110* pFirst, Element_140558110* pLast);   // 0x0000000140528B80
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140562740(Vector_140558110* pThis, Element_140558110* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140562740
// iblis: differs the same object, seen through the types this unit names
Element_140558110* sub_00000001405627D0(void* pAllocator, Element_140558110* pFirst, Element_140558110* pLast, Element_140558110* pDest);   // 0x00000001405627D0
// iblis: differs the same object, seen through the types this unit names
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x0000000140558110
Element_140558110* sub_0000000140558110(Vector_140558110* pThis, Element_140558110* pPos, const Element_140558110* pValue)
{
    Element_140558110* pBegin = pThis->pBegin;
    long long nPos = pPos - pBegin;
    long long nSize = pThis->pEnd - pBegin;
    if ((unsigned long long)nSize == 0xffffffffull)
        sub_0000000140177220();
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
    IAllocator_14066C7B0* allocator = sub_000000014066C7B0();
    auto allocate = (*(void*(***)(IAllocator_14066C7B0*, unsigned long long, unsigned long long))allocator)[1];
    Element_140558110* pNew = (Element_140558110*)allocate(allocator, nNewCapacity * sizeof(Element_140558110), 8);
    Element_140558110* pSlot = pNew + nPos;
    sub_0000000140557FA0(nullptr, pSlot, pValue);
    Element_140558110* pEnd = pThis->pEnd;
    Element_140558110* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_140558110* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_0000000140557FA0(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_0000000140528B80(pDest, pDest);
    }
    else
    {
        sub_00000001405627D0(nullptr, pOld, pPos, pNew);
        sub_00000001405627D0(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_0000000140562740(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
