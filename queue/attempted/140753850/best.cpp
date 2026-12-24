extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550

// The standard library's vector of 4-byte values, on the engine allocator.
struct Vector_140753850
{
    int* pFirst;                            // 0x00
    int* pLast;                             // 0x08
    int* pEnd;                              // 0x10

    Vector_140753850(const Vector_140753850& o);

    static int* Ucopy(const int* pBegin, const int* pEnd2, int* pDest)
    {
        const char* pBeginCh = (const char*)pBegin;
        const char* pEndCh = (const char*)pEnd2;
        char* pDestCh = (char*)pDest;
        const unsigned long long nBytes = (unsigned long long)(pEndCh - pBeginCh);
        memcpy(pDestCh, pBeginCh, nBytes);
        return (int*)(pDestCh + nBytes);
    }

    void BuyRaw(unsigned long long nCount)
    {
        if (nCount > 0x3FFFFFFFFFFFFFFFull)
            sub_0000000140751550();
        int* pNew = (int*)sub_0000000140752F30(nCount * sizeof(int));
        pFirst = pNew;
        pLast = pNew;
        pEnd = pNew + nCount;
    }
};

// Copy constructor: buys exactly the source's size and copies the values.
// 0x0000000140753850
Vector_140753850::Vector_140753850(const Vector_140753850& o) : pFirst(0), pLast(0), pEnd(0)
{
    const int* pSrcFirst = o.pFirst;
    const int* pSrcLast = o.pLast;
    if (pSrcFirst != pSrcLast)
    {
        BuyRaw((unsigned long long)(pSrcLast - pSrcFirst));
        pLast = Ucopy(pSrcFirst, pSrcLast, pFirst);
    }
}
