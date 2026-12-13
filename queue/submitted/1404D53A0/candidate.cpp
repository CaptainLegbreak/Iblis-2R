typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Member_1404D54C0
{
    void* aData[0x58 / 8];

    Member_1404D54C0(const Member_1404D54C0& other);   // 0x00000001404D54C0
};

struct Element_1404D53A0
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    Member_1404D54C0 tMember;               // 0x08
    void* p60;                              // 0x60
    int n68;                                // 0x68
    void* p70;                              // 0x70
};

// Copies the elements of [pFirst, pLast) into uninitialised storage at pDest and returns the end of the copies.
// 0x00000001404D53A0
Element_1404D53A0* sub_00000001404D53A0(const Element_1404D53A0* pFirst, const Element_1404D53A0* pLast,
                                         Element_1404D53A0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->nFirst = pFirst->nFirst;
        pDest->nSecond = pFirst->nSecond;
        new (&pDest->tMember) Member_1404D54C0(pFirst->tMember);
        pDest->p60 = pFirst->p60;
        pDest->n68 = pFirst->n68;
        pDest->p70 = pFirst->p70;
    }
    return pDest;
}
