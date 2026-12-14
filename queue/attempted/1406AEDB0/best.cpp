struct Page_1406AEDB0
{
    unsigned char pad000[0x55C];
    int nFirstId;                        // 0x55C
};

struct Book_1406AEDB0
{
    unsigned char pad000[0x118];
    int nId;                             // 0x118
    bool bOpen;                          // 0x11C
    unsigned char pad11D[0x1CC - 0x11D];
    int nPageCount;                      // 0x1CC
    Page_1406AEDB0** ppPages;            // 0x1D0
    unsigned long long nPagesSize;       // 0x1D8

};

// 0x00000001406AEDB0
Page_1406AEDB0* sub_00000001406AEDB0(Book_1406AEDB0* pBook)
{
    Page_1406AEDB0* pResult = nullptr;
    if (pBook->bOpen)
    {
        long long nCount = pBook->nPageCount;
        int nId = pBook->nId;
        if (nCount)
        {
            int nFirst = pBook->ppPages[0]->nFirstId;
            if (nId >= nFirst)
            {
                int nLast = (unsigned long long)nCount < pBook->nPagesSize ? (int)nCount : (int)pBook->nPagesSize;
                if (nId <= pBook->ppPages[nLast - 1]->nFirstId)
                {
                    int nIndex = nId - nFirst;
                    if (nIndex >= 0 && (unsigned long long)nIndex < pBook->nPagesSize)
                        pResult = pBook->ppPages[nIndex];
                }
            }
        }
    }
    return pResult;
}
