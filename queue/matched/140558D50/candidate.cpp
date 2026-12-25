struct IAllocator_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs the same object, seen through the types this unit names

struct Element_140558D50
{
    char aData[0x70];
};
struct Vector_140558D50
{
    Element_140558D50* pBegin;              // 0x00
    Element_140558D50* pEnd;                // 0x08
    Element_140558D50* pCapacity;           // 0x10
};

void sub_0000000140558C40(void* pAllocator, Element_140558D50* pDest, const Element_140558D50* pSrc);   // 0x0000000140558C40
// iblis: differs the same object, seen through the types this unit names
void sub_00000001405288B0(Element_140558D50* pFirst, Element_140558D50* pLast);   // 0x00000001405288B0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140562220(Vector_140558D50* pThis, Element_140558D50* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140562220
// iblis: differs the same object, seen through the types this unit names
Element_140558D50* sub_00000001405622B0(void* pAllocator, Element_140558D50* pFirst, Element_140558D50* pLast, Element_140558D50* pDest);   // 0x00000001405622B0
// iblis: differs the same object, seen through the types this unit names
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x0000000140558D50
Element_140558D50* sub_0000000140558D50(Vector_140558D50* pThis, Element_140558D50* pPos, const Element_140558D50* pValue)
{
    Element_140558D50* pBegin = pThis->pBegin;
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
    Element_140558D50* pNew = (Element_140558D50*)allocate(allocator, nNewCapacity * sizeof(Element_140558D50), 8);
    Element_140558D50* pSlot = pNew + nPos;
    sub_0000000140558C40(nullptr, pSlot, pValue);
    Element_140558D50* pEnd = pThis->pEnd;
    Element_140558D50* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_140558D50* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_0000000140558C40(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_00000001405288B0(pDest, pDest);
    }
    else
    {
        sub_00000001405622B0(nullptr, pOld, pPos, pNew);
        sub_00000001405622B0(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_0000000140562220(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
