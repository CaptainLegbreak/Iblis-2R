// An element: a small vector of 16-byte entries with room for four in place, a value and a weak reference.
struct Element_140597430
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char aStorage[0x40];                    // 0x18
    unsigned long long nValue;              // 0x58
    void* pRep;                             // 0x60 (weak reference)
};

void sub_000000014057F120(Element_140597430* pDest, Element_140597430* pSource);   // 0x000000014057F120
// iblis: differs takes over the source's small vector (the first 0x58 bytes of each element)
void sub_0000000140597430(Element_140597430* pBegin, Element_140597430* pEnd);   // 0x0000000140597430

// The element's move constructor.
inline void MoveConstruct_1405D1240(Element_140597430* pDest, Element_140597430* pSource)
{
    pDest->nCount = 0;
    pDest->nHandle = (long long)0x8000000000000004;
    pDest->pData = pDest->aStorage;
    sub_000000014057F120(pDest, pSource);
    pDest->nValue = pSource->nValue;
    pDest->pRep = pSource->pRep;
    pSource->pRep = nullptr;
}

// The copy guard of the standard uninitialized move: destroys what it built unless released.
struct Backout_1405D1240
{
    Element_140597430* pFirst;
    Element_140597430* pLast;
    explicit Backout_1405D1240(Element_140597430* pDest) : pFirst(pDest), pLast(pDest) {}
    ~Backout_1405D1240() { sub_0000000140597430(pFirst, pLast); }
    Element_140597430* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves [pFirst, pLast) into the raw storage at pDest and returns its end.
// 0x00000001405D1240
Element_140597430* sub_00000001405D1240(void* pUnused, Element_140597430* pFirst, Element_140597430* pLast, Element_140597430* pDest)
{ Element_140597430* l_pFirst = pFirst;
    Backout_1405D1240 tBackout(pDest);
    for (; l_pFirst != pLast; ++l_pFirst)
    {
        MoveConstruct_1405D1240(tBackout.pLast, l_pFirst);
        ++tBackout.pLast;
    }
    return tBackout.Release();
}
