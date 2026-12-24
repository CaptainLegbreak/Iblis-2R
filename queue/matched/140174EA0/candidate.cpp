struct Object_1401743D0;

// An EnTT meta_any (0x28 bytes): its basic_any manager, 16 bytes of storage, then two more pointers.
struct Element_1401743D0
{
    void (*pfnManage)(int nOperation, Element_1401743D0* pSelf, Element_1401743D0* pOther);   // 0x00
    char aStorage[0x18];                                                                       // 0x08
    Object_1401743D0* pObject;                                                                 // 0x20
};
void sub_00000001401743D0(Element_1401743D0* pFirst, Element_1401743D0* pLast);   // 0x00000001401743D0

int sub_0000000140078600();   // 0x0000000140078600

struct Vector_140174EA0
{
    Element_1401743D0* pFirst;              // 0x00
    Element_1401743D0* pLast;               // 0x08
    Element_1401743D0* pEnd;                // 0x10
};
struct ValueInitTag_140174EA0 {};
// std::vector::_Resize_reallocate; LTCG dropped its tag argument (index 2), so this match needs that ltcg_dropped_args entry.
Element_1401743D0* sub_0000000140177040(Vector_140174EA0* pVector, unsigned long long nNewSize, const ValueInitTag_140174EA0& tTag);   // 0x0000000140177040

// The element's default constructor: the empty manager and everything else zero.
inline void Construct_140174EA0(Element_1401743D0* pElement)
{
    *(void**)&pElement->aStorage[0x8] = nullptr;
    pElement->pfnManage = (void (*)(int, Element_1401743D0*, Element_1401743D0*))&sub_0000000140078600;
    *(void**)&pElement->aStorage[0x0] = nullptr;
    *(void**)&pElement->aStorage[0x10] = nullptr;
    pElement->pObject = nullptr;
}

// std::vector<meta_any>::resize(nNewSize): shrinks by destroying the tail, grows in place with default elements, or
// reallocates.
// 0x0000000140174EA0
void sub_0000000140174EA0(Vector_140174EA0* pThis, unsigned long long nNewSize)
{
    Element_1401743D0* pLast = pThis->pLast;
    const unsigned long long nOldSize = pLast - pThis->pFirst;
    if (nNewSize < nOldSize)
    {
        Element_1401743D0* pNewLast = pThis->pFirst + nNewSize;
        sub_00000001401743D0(pNewLast, pLast);
        pThis->pLast = pNewLast;
    }
    else if (nNewSize > nOldSize)
    {
        const unsigned long long nCapacity = pThis->pEnd - pThis->pFirst;
        if (nNewSize > nCapacity)
        {
            // the value-initialisation tag (an empty object); LTCG dropped this argument (reviewed entry, 9ac490f74d)
            ValueInitTag_140174EA0 tTag;
            sub_0000000140177040(pThis, nNewSize, tTag);
        }
        else
        {
            Element_1401743D0* p = pLast;
            for (unsigned long long nAdd = nNewSize - nOldSize; nAdd; --nAdd, ++p)
                Construct_140174EA0(p);
            // the construction guard's destructor: destroys what it still owns, nothing once released
            sub_00000001401743D0(p, p);
            pThis->pLast = p;
        }
    }
}
