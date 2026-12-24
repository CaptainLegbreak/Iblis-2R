struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_1401B1D20;

// An EnTT meta_any (0x28 bytes): its basic_any (manager and 16 bytes of storage), its vtable and its type node.
struct Element_1401B1D20
{
    void (*pfnManage)(int nOperation, Element_1401B1D20* pSelf, Element_1401B1D20* pOther);   // 0x00
    void* aStorage[2];                                                                         // 0x08
    void* pVtable;                                                                             // 0x18
    Object_1401B1D20* pNode;                                                                   // 0x20
};
void sub_00000001401B1D20(Element_1401B1D20* pFirst, Element_1401B1D20* pLast);   // 0x00000001401B1D20
void sub_00000001401AE050(Element_1401B1D20* pFirst, Element_1401B1D20* pSecond);   // 0x00000001401AE050
int sub_0000000140087430();   // 0x0000000140087430
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70

struct Vector_1401B4990
{
    Element_1401B1D20* pFirst;              // 0x00
    Element_1401B1D20* pLast;               // 0x08
    Element_1401B1D20* pEnd;                // 0x10
};
struct ValueInitTag_1401B4990 {};

// The element's default constructor: the empty manager and everything else zero.
__forceinline void Construct_1401B4990(Element_1401B1D20* pElement)
{
    pElement->aStorage[1] = nullptr;
    pElement->pfnManage = (void (*)(int, Element_1401B1D20*, Element_1401B1D20*))&sub_0000000140087430;
    pElement->aStorage[0] = nullptr;
    pElement->pVtable = nullptr;
    pElement->pNode = nullptr;
}

// The move constructor: an empty value, then swapped with the source.
__forceinline void MoveConstruct_1401B4990(Element_1401B1D20* pElement, Element_1401B1D20* pOther)
{
    pElement->pfnManage = (void (*)(int, Element_1401B1D20*, Element_1401B1D20*))&sub_0000000140087430;
    pElement->aStorage[0] = nullptr;
    pElement->pVtable = nullptr;
    pElement->pNode = nullptr;
    sub_00000001401AE050(pElement, pOther);
    void* pVtable = pElement->pVtable;
    pElement->pVtable = pOther->pVtable;
    pOther->pVtable = pVtable;
    Object_1401B1D20* pNode = pElement->pNode;
    pElement->pNode = pOther->pNode;
    pOther->pNode = pNode;
}

// std::vector<meta_any>::_Resize_reallocate: grows to nNewSize with default elements in a new array.
// 0x00000001401B4990
void sub_00000001401B4990(Vector_1401B4990* pThis, unsigned long long nNewSize, const ValueInitTag_1401B4990& tVal)
{
    if (nNewSize > 0xFFFFFFFF)
        sub_00000001401B4B70();

    const unsigned long long nOldSize = pThis->pLast - pThis->pFirst;
    const unsigned long long nOldCapacity = pThis->pEnd - pThis->pFirst;
    unsigned long long nNewCapacity = 0xFFFFFFFF;
    if (nOldCapacity <= 0xFFFFFFFF - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }

    Element_1401B1D20* pNew = (Element_1401B1D20*)sub_00000001406DC3E0()->Allocate(nNewCapacity * sizeof(Element_1401B1D20), 8);
    Element_1401B1D20* p = pNew + nOldSize;
    for (unsigned long long n = nNewSize - nOldSize; n; --n, ++p)
        Construct_1401B4990(p);
    sub_00000001401B1D20(p, p);

    Element_1401B1D20* pTo = pNew;
    for (Element_1401B1D20* pFrom = pThis->pFirst; pFrom != pThis->pLast; ++pFrom, ++pTo)
        MoveConstruct_1401B4990(pTo, pFrom);
    sub_00000001401B1D20(pTo, pTo);

    if (pThis->pFirst)
    {
        sub_00000001401B1D20(pThis->pFirst, pThis->pLast);
        if (Element_1401B1D20* pOld = pThis->pFirst)
            sub_00000001406DC3E0()->Free(pOld);
    }
    pThis->pFirst = pNew;
    pThis->pLast = pNew + nNewSize;
    pThis->pEnd = pNew + nNewCapacity;
}
