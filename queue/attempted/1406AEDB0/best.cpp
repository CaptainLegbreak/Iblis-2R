struct Page_1406AEDB0
{
    unsigned char pad000[0x55C];
    int nFirstId;                        // 0x55C
};

struct Span_1406AEDB0
{
    Page_1406AEDB0** pData;              // 0x00
    unsigned long long nSize;            // 0x08

    __forceinline Page_1406AEDB0* Last(int nCount) const { return pData[(unsigned long long)nCount < nSize ? nCount - 1 : (int)nSize - 1]; }
    __forceinline Page_1406AEDB0* Last2(long long nCount) const { int n = (unsigned long long)nCount < nSize ? (int)nCount : (int)nSize; return pData[n - 1]; }
    __forceinline Page_1406AEDB0* At(int i) const { return i >= 0 && (unsigned long long)i < nSize ? pData[i] : nullptr; }
    __forceinline Page_1406AEDB0* Find(int nId, long long nCount) const
    {
        Page_1406AEDB0* pResult = nullptr;
        if (nCount)
        {
            int nFirst = pData[0]->nFirstId;
            if (nId >= nFirst)
            {
            Page_1406AEDB0* pLast = Last2(nCount);
            if (nId <= pLast->nFirstId)
                {
                    int i = nId - nFirst;
                    if (i >= 0 && (unsigned long long)i < nSize)
                        pResult = pData[i];
                }
            }
        }
        return pResult;
    }
};

struct Book_1406AEDB0
{
    unsigned char pad000[0x118];
    int nId;                             // 0x118
    bool bOpen;                          // 0x11C
    unsigned char pad11D[0x1CC - 0x11D];
    int nPageCount;                      // 0x1CC
    Span_1406AEDB0 tPages;               // 0x1D0
};

// The page that holds the id the book is at, or null.
// 0x00000001406AEDB0
Page_1406AEDB0* sub_00000001406AEDB0(Book_1406AEDB0* pBook)
{
    Page_1406AEDB0* pPage = nullptr;
    if (pBook->bOpen)
        { const long long nCount = pBook->nPageCount; const int nId = pBook->nId; pPage = pBook->tPages.Find(nId, nCount); };
    return pPage;
}

