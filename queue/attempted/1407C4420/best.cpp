extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
[[noreturn]] void sub_00000001407C2090();   // 0x00000001407C2090

// The standard library's vector of 4-byte values, on the engine allocator.
struct Vector_1407C4420
{
    int* pFirst;                            // 0x00
    int* pLast;                             // 0x08
    int* pEnd;                              // 0x10

    Vector_1407C4420(const Vector_1407C4420& o);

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
            sub_00000001407C2090();
        int* pNew = (int*)sub_00000001407C3B00(nCount * sizeof(int));
        pFirst = pNew;
        pLast = pNew;
        pEnd = pNew + nCount;
    }
};

// Copy constructor: buys exactly the source's size and copies the values.
// 0x00000001407C4420
Vector_1407C4420::Vector_1407C4420(const Vector_1407C4420& o) : pFirst(0), pLast(0), pEnd(0)
{
    const int* pSrcFirst = o.pFirst;
    const int* pSrcLast = o.pLast;
    if (pSrcFirst != pSrcLast)
    {
        BuyRaw((unsigned long long)(pSrcLast - pSrcFirst));
        pLast = Ucopy(pSrcFirst, pSrcLast, pFirst);
    }
}
