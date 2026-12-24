typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Member_140488DA0
{
    void* aData[0x58 / 8];

    Member_140488DA0(const Member_140488DA0& other);   // 0x0000000140488DA0
};

struct Element_140488C80
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    Member_140488DA0 tMember;               // 0x08
    void* p60;                              // 0x60
    int n68;                                // 0x68
    void* p70;                              // 0x70
};

// Copies the elements of [pFirst, pLast) into uninitialised storage at pDest and returns the end of the copies.
// 0x0000000140488C80
Element_140488C80* sub_0000000140488C80(const Element_140488C80* pFirst, const Element_140488C80* pLast,
                                         Element_140488C80* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nFirst = pFirst->nFirst;
        pDest->nSecond = pFirst->nSecond;
        new (&pDest->tMember) Member_140488DA0(pFirst->tMember);
        pDest->p60 = pFirst->p60;
        pDest->n68 = pFirst->n68;
        pDest->p70 = pFirst->p70;
    }
    return pDest;
}
