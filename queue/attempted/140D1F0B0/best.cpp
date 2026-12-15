extern const char g_000000014179CD28[];   // 0x000000014179CD28
extern const char g_000000014179CDF8[];   // 0x000000014179CDF8

struct Derived_140D1F0B0
{
    const void* pVtbl;                       // 0x00
    bool b08;                                // 0x08
    long long n10;                           // 0x10
    long long n18;                           // 0x18
    long long n20;                           // 0x20
    bool b28;                                // 0x28
    long long n30;                           // 0x30
    long long n38;                           // 0x38
    long long n40;                           // 0x40
    bool b48;                                // 0x48
    int n4C;                                 // 0x4C
    bool b50;                                // 0x50
};

// The inlined copy constructors: the base sets its vtable and copies its fields, then the derived class.
inline void CopyConstruct_140D1F0B0(Derived_140D1F0B0* pDest, const Derived_140D1F0B0* pSource)
{
    pDest->pVtbl = g_000000014179CD28;
    pDest->b08 = pSource->b08;
    pDest->n10 = pSource->n10;
    pDest->n18 = pSource->n18;
    pDest->n20 = pSource->n20;
    pDest->b28 = pSource->b28;
    pDest->n30 = pSource->n30;
    pDest->n38 = pSource->n38;
    pDest->pVtbl = g_000000014179CDF8;
    pDest->n40 = pSource->n40;
    pDest->b48 = pSource->b48;
    pDest->n4C = pSource->n4C;
    pDest->b50 = pSource->b50;
}

// Copy-constructs [pFirst, pLast) into uninitialized storage at pDest; returns the end of the copies.
// 0x0000000140D1F0B0
Derived_140D1F0B0* sub_0000000140D1F0B0(const Derived_140D1F0B0* pFirst, const Derived_140D1F0B0* pLast,
                                        Derived_140D1F0B0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        CopyConstruct_140D1F0B0(pDest, pFirst);
    return pDest;
}
