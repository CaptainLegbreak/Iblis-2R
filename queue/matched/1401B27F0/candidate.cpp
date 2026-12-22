struct Object_1401B1D20;

// An EnTT meta_any (0x28 bytes): its basic_any manager, 16 bytes of storage, then two more pointers.
struct Element_1401B1D20
{
    void (*pfnManage)(int nOperation, Element_1401B1D20* pSelf, Element_1401B1D20* pOther);   // 0x00
    char aStorage[0x18];                                                                       // 0x08
    Object_1401B1D20* pObject;                                                                 // 0x20
};
void sub_00000001401B1D20(Element_1401B1D20* pFirst, Element_1401B1D20* pLast);   // 0x00000001401B1D20

int sub_0000000140087430();   // 0x0000000140087430

struct Vector_1401B27F0
{
    Element_1401B1D20* pFirst;              // 0x00
    Element_1401B1D20* pLast;               // 0x08
    Element_1401B1D20* pEnd;                // 0x10
};
struct ValueInitTag_1401B27F0 {};
// std::vector::_Resize_reallocate; LTCG dropped its tag argument (index 2), so this match needs that ltcg_dropped_args entry.
Element_1401B1D20* sub_00000001401B4990(Vector_1401B27F0* pVector, unsigned long long nNewSize, const ValueInitTag_1401B27F0& tTag);   // 0x00000001401B4990

// The element's default constructor: the empty manager and everything else zero.
inline void Construct_1401B27F0(Element_1401B1D20* pElement)
{
    *(void**)&pElement->aStorage[0x8] = nullptr;
    pElement->pfnManage = (void (*)(int, Element_1401B1D20*, Element_1401B1D20*))&sub_0000000140087430;
    *(void**)&pElement->aStorage[0x0] = nullptr;
    *(void**)&pElement->aStorage[0x10] = nullptr;
    pElement->pObject = nullptr;
}

// std::vector<meta_any>::resize(nNewSize): shrinks by destroying the tail, grows in place with default elements, or
// reallocates.
// 0x00000001401B27F0
void sub_00000001401B27F0(Vector_1401B27F0* pThis, unsigned long long nNewSize)
{
    Element_1401B1D20* pLast = pThis->pLast;
    const unsigned long long nOldSize = pLast - pThis->pFirst;
    if (nNewSize < nOldSize)
    {
        Element_1401B1D20* pNewLast = pThis->pFirst + nNewSize;
        sub_00000001401B1D20(pNewLast, pLast);
        pThis->pLast = pNewLast;
    }
    else if (nNewSize > nOldSize)
    {
        const unsigned long long nCapacity = pThis->pEnd - pThis->pFirst;
        if (nNewSize > nCapacity)
        {
            // the value-initialisation tag (an empty object); LTCG dropped this argument (reviewed entry, 9ac490f74d)
            ValueInitTag_1401B27F0 tTag;
            sub_00000001401B4990(pThis, nNewSize, tTag);
        }
        else
        {
            Element_1401B1D20* p = pLast;
            for (unsigned long long nAdd = nNewSize - nOldSize; nAdd; --nAdd, ++p)
                Construct_1401B27F0(p);
            // the construction guard's destructor: destroys what it still owns, nothing once released
            sub_00000001401B1D20(p, p);
            pThis->pLast = p;
        }
    }
}
