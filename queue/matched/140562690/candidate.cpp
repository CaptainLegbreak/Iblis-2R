// An element: a small vector of 16-byte entries with room for four in place, a value and a weak reference.
struct Element_140528B00
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char aStorage[0x40];                    // 0x18
    unsigned long long nValue;              // 0x58
    void* pRep;                             // 0x60 (weak reference)
};

void sub_0000000140510710(Element_140528B00* pDest, Element_140528B00* pSource);   // 0x0000000140510710
// iblis: differs takes over the source's small vector (the first 0x58 bytes of each element)
void sub_0000000140528B00(Element_140528B00* pBegin, Element_140528B00* pEnd);   // 0x0000000140528B00

// The element's move constructor.
inline void MoveConstruct_140562690(Element_140528B00* pDest, Element_140528B00* pSource)
{
    pDest->nCount = 0;
    pDest->nHandle = (long long)0x8000000000000004;
    pDest->pData = pDest->aStorage;
    sub_0000000140510710(pDest, pSource);
    pDest->nValue = pSource->nValue;
    pDest->pRep = pSource->pRep;
    pSource->pRep = nullptr;
}

// The copy guard of the standard uninitialized move: destroys what it built unless released.
struct Backout_140562690
{
    Element_140528B00* pFirst;
    Element_140528B00* pLast;
    explicit Backout_140562690(Element_140528B00* pDest) : pFirst(pDest), pLast(pDest) {}
    ~Backout_140562690() { sub_0000000140528B00(pFirst, pLast); }
    Element_140528B00* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves [pFirst, pLast) into the raw storage at pDest and returns its end.
// 0x0000000140562690
Element_140528B00* sub_0000000140562690(void* pUnused, Element_140528B00* pFirst, Element_140528B00* pLast, Element_140528B00* pDest)
{ Element_140528B00* l_pFirst = pFirst;
    Backout_140562690 tBackout(pDest);
    for (; l_pFirst != pLast; ++l_pFirst)
    {
        MoveConstruct_140562690(tBackout.pLast, l_pFirst);
        ++tBackout.pLast;
    }
    return tBackout.Release();
}
