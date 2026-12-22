struct Report_14153E880
{
    unsigned long long n00;             // 0x00
    unsigned long long n08;             // 0x08
    unsigned long long n10;             // 0x10
    unsigned long long n18;             // 0x18
    unsigned long long n20;             // 0x20
    unsigned long long n28;             // 0x28
};

struct Entry_14153FAD0
{
    bool bUsed;                         // 0x00
    char pad01;
    unsigned short nVendorId;           // 0x02
    unsigned short nProductId;          // 0x04
    char pad06[0x14 - 0x06];
    int nId;                            // 0x14
    char pad18[0x23C8 - 0x18];
    Report_14153E880* pCurrent;         // 0x23C8
    struct Owned
    {
        Report_14153E880* p;
        Report_14153E880* Release() { Report_14153E880* q = p; if (q) p = nullptr; return q; }
    } tNext;                            // 0x23D0
    char pad23D8[0x2408 - 0x23D8];
};

typedef void (*ReadCallback_14153E880)(void* pContext, void* pResult, int nId);

long sub_0000000141545AA0();   // 0x0000000141545AA0
void sub_0000000141545AD0();   // 0x0000000141545AD0
Entry_14153FAD0* sub_000000014153FAD0(int nId);   // 0x000000014153FAD0
bool sub_000000014153FB30(unsigned short vendorId, unsigned short productId);   // 0x000000014153FB30
void sub_0000000141540F80(int nId, Report_14153E880* pReport, unsigned short nSize, ReadCallback_14153E880 pfnCallback);   // 0x0000000141540F80

// Read completion: clears the finished report, moves the queued one in and, if there is one, starts the next read.
// 0x000000014153E880
void sub_000000014153E880(void* pContext, void* pResult, int nId)
{
    if (sub_0000000141545AA0())
        return;
    Entry_14153FAD0* pEntry = sub_000000014153FAD0(nId);
    if (pEntry)
    {
        if (Report_14153E880* pDone = pEntry->pCurrent)
        {
            pDone->n00 = 0;
            pDone->n08 = 0;
            pDone->n10 = 0;
            pDone->n18 = 0;
            pDone->n20 = 0;
            pDone->n28 = 0;
        }
        pEntry->pCurrent = pEntry->tNext.Release();
        if (pEntry->pCurrent)
        {
            unsigned short nSize = 0x20;
            if (sub_000000014153FB30(pEntry->nVendorId, pEntry->nProductId))
                nSize = 0x30;
            sub_0000000141540F80(pEntry->nId, pEntry->pCurrent, nSize, sub_000000014153E880);
        }
    }
    sub_0000000141545AD0();
}
