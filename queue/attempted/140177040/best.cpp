struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_1401743D0;

// An EnTT meta_any (0x28 bytes): its basic_any (manager and 16 bytes of storage), its vtable and its type node.
struct Element_1401743D0
{
    void (*pfnManage)(int nOperation, Element_1401743D0* pSelf, Element_1401743D0* pOther);   // 0x00
    void* aStorage[2];                                                                         // 0x08
    void* pVtable;                                                                             // 0x18
    Object_1401743D0* pNode;                                                                   // 0x20
};
void sub_00000001401743D0(Element_1401743D0* pFirst, Element_1401743D0* pLast);   // 0x00000001401743D0
void sub_0000000140170700(Element_1401743D0* pFirst, Element_1401743D0* pSecond);   // 0x0000000140170700
int sub_0000000140078600();   // 0x0000000140078600
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220

struct Vector_140177040
{
    Element_1401743D0* pFirst;              // 0x00
    Element_1401743D0* pLast;               // 0x08
    Element_1401743D0* pEnd;                // 0x10
};
struct ValueInitTag_140177040 {};

// The element's default constructor: the empty manager and everything else zero.
__forceinline void Construct_140177040(Element_1401743D0* pElement)
{
    pElement->aStorage[1] = nullptr;
    pElement->pfnManage = (void (*)(int, Element_1401743D0*, Element_1401743D0*))&sub_0000000140078600;
    pElement->aStorage[0] = nullptr;
    pElement->pVtable = nullptr;
    pElement->pNode = nullptr;
}

// The move constructor: an empty value, then swapped with the source.
__forceinline void MoveConstruct_140177040(Element_1401743D0* pElement, Element_1401743D0* pOther)
{
    pElement->pfnManage = (void (*)(int, Element_1401743D0*, Element_1401743D0*))&sub_0000000140078600;
    pElement->aStorage[0] = nullptr;
    pElement->pVtable = nullptr;
    pElement->pNode = nullptr;
    sub_0000000140170700(pElement, pOther);
    void* pVtable = pElement->pVtable;
    pElement->pVtable = pOther->pVtable;
    pOther->pVtable = pVtable;
    Object_1401743D0* pNode = pElement->pNode;
    pElement->pNode = pOther->pNode;
    pOther->pNode = pNode;
}

// std::vector<meta_any>::_Resize_reallocate: grows to nNewSize with default elements in a new array.
// 0x0000000140177040
void sub_0000000140177040(Vector_140177040* pThis, unsigned long long nNewSize, const ValueInitTag_140177040& tVal)
{
    if (nNewSize > 0xFFFFFFFF)
        sub_0000000140177220();

    const unsigned long long nOldSize = pThis->pLast - pThis->pFirst;
    const unsigned long long nOldCapacity = pThis->pEnd - pThis->pFirst;
    unsigned long long nNewCapacity = 0xFFFFFFFF;
    if (nOldCapacity <= 0xFFFFFFFF - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }

    Element_1401743D0* pNew = (Element_1401743D0*)sub_000000014066C7B0()->Allocate(nNewCapacity * sizeof(Element_1401743D0), 8);
    Element_1401743D0* p = pNew + nOldSize;
    for (unsigned long long n = nNewSize - nOldSize; n; --n, ++p)
        Construct_140177040(p);
    sub_00000001401743D0(p, p);

    Element_1401743D0* pTo = pNew;
    for (Element_1401743D0* pFrom = pThis->pFirst; pFrom != pThis->pLast; ++pFrom, ++pTo)
        MoveConstruct_140177040(pTo, pFrom);
    sub_00000001401743D0(pTo, pTo);

    if (pThis->pFirst)
    {
        sub_00000001401743D0(pThis->pFirst, pThis->pLast);
        if (Element_1401743D0* pOld = pThis->pFirst)
            sub_000000014066C7B0()->Free(pOld);
    }
    pThis->pFirst = pNew;
    pThis->pLast = pNew + nNewSize;
    pThis->pEnd = pNew + nNewCapacity;
}
