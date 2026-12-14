struct Payload_1402A5F00
{
    void* aData[0xB8 / 8];

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Bound_14090E7A0
{
    Payload_1402A5F00 tPayload0;            // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC
};

// Move-constructs the elements of [pFirst, pLast) into the raw storage at pDest; returns the end of the new range.
// 0x0000000140839F40
Bound_14090E7A0* sub_0000000140839F40(void* pAllocator, Bound_14090E7A0* pFirst, Bound_14090E7A0* pLast, Bound_14090E7A0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (&pDest->tPayload0) Payload_1402A5F00(static_cast<Payload_1402A5F00&&>(pFirst->tPayload0));
        pDest->nB8 = pFirst->nB8;
        pDest->bBC = pFirst->bBC;
    }
    return pDest;
}
