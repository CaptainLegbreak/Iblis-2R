struct IAllocator_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs the same object, seen through the types this unit names

struct Element_140857A70
{
    char aData[0x290];
};
struct Vector_140857A70
{
    Element_140857A70* pBegin;              // 0x00
    Element_140857A70* pEnd;                // 0x08
    Element_140857A70* pCapacity;           // 0x10
};

void sub_00000001408540B0(void* pAllocator, Element_140857A70* pDest, const Element_140857A70* pSrc);   // 0x00000001408540B0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140548600(Element_140857A70* pFirst, Element_140857A70* pLast);   // 0x0000000140548600
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140846C60(Vector_140857A70* pThis, Element_140857A70* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846C60
// iblis: differs the same object, seen through the types this unit names
Element_140857A70* sub_0000000140858350(void* pAllocator, Element_140857A70* pFirst, Element_140857A70* pLast, Element_140857A70* pDest);   // 0x0000000140858350
// iblis: differs the same object, seen through the types this unit names
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3.

// 0x0000000140857A70
Element_140857A70* sub_0000000140857A70(Vector_140857A70* pThis, Element_140857A70* pPos, const Element_140857A70* pValue)
{
    Element_140857A70* pBegin = pThis->pBegin;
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
    Element_140857A70* pNew = (Element_140857A70*)allocate(allocator, nNewCapacity * sizeof(Element_140857A70), 8);
    Element_140857A70* pSlot = pNew + nPos;
    sub_00000001408540B0(nullptr, pSlot, pValue);
    Element_140857A70* pEnd = pThis->pEnd;
    Element_140857A70* pOld = pThis->pBegin;
    if (pPos == pEnd)
    {
        Element_140857A70* pDest = pNew;
        if (pOld != pEnd)
        {
            do
            {
                sub_00000001408540B0(nullptr, pDest, pOld);
                ++pDest;
                ++pOld;
            } while (pOld != pEnd);
        }
        sub_0000000140548600(pDest, pDest);
    }
    else
    {
        sub_0000000140858350(nullptr, pOld, pPos, pNew);
        sub_0000000140858350(nullptr, pPos, pThis->pEnd, pSlot + 1);
    }
    sub_0000000140846C60(pThis, pNew, nNewSize, nNewCapacity);
    return pSlot;
}
