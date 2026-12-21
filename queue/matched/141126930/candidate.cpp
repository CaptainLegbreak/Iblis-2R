// Erases one element from an array of 0x68-byte polymorphic elements: moves each later element down one place,
// destroys what is left at the end and shrinks the count.
struct Element_141126930;
void sub_00000001411A0340(Element_141126930* pThis, Element_141126930* pOther);   // 0x00000001411A0340
struct Element_141126930
{
    virtual ~Element_141126930();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    char aUnk08[0x60];

    Element_141126930& operator=(Element_141126930&& tOther)
    {
        if (&tOther != this)
        {
            Clear();
            sub_00000001411A0340(this, &tOther);
        }
        return *this;
    }
};
struct Owner_141126930
{
    char aUnk00[0xB0];
    Element_141126930* pElements;           // 0xB0
    unsigned long long nElements;           // 0xB8
};
// 0x0000000141126930
void sub_0000000141126930(Owner_141126930* pThis, Element_141126930** ppWhere)
{
    Element_141126930* pDest = *ppWhere;
    Element_141126930* pEnd = pThis->pElements + pThis->nElements;
    for (Element_141126930* pNext = pDest + 1; pNext != pEnd; ++pNext)
    {
        *pDest = static_cast<Element_141126930&&>(*pNext);
        pDest = pNext;
    }
    for (Element_141126930* pLast = pThis->pElements + pThis->nElements; pDest != pLast; ++pDest)
        pDest->~Element_141126930();
    --pThis->nElements;
}
