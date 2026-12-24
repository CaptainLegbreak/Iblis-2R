struct Report_1414B0240
{
    unsigned long long n00;             // 0x00
    unsigned long long n08;             // 0x08
    unsigned long long n10;             // 0x10
    unsigned long long n18;             // 0x18
    unsigned long long n20;             // 0x20
    unsigned long long n28;             // 0x28
};

struct Entry_1414B1490
{
    bool bUsed;                         // 0x00
    char pad01;
    unsigned short nVendorId;           // 0x02
    unsigned short nProductId;          // 0x04
    char pad06[0x14 - 0x06];
    int nId;                            // 0x14
    char pad18[0x23C8 - 0x18];
    Report_1414B0240* pCurrent;         // 0x23C8
    struct Owned
    {
        Report_1414B0240* p;
        Report_1414B0240* Release() { Report_1414B0240* q = p; if (q) p = nullptr; return q; }
    } tNext;                            // 0x23D0
    char pad23D8[0x2408 - 0x23D8];
};

typedef void (*ReadCallback_1414B0240)(void* pContext, void* pResult, int nId);

long sub_00000001414B7460();   // 0x00000001414B7460
void sub_00000001414B7490();   // 0x00000001414B7490
Entry_1414B1490* sub_00000001414B1490(int nId);   // 0x00000001414B1490
bool sub_00000001414B14F0(unsigned short vendorId, unsigned short productId);   // 0x00000001414B14F0
void sub_00000001414B2940(int nId, Report_1414B0240* pReport, unsigned short nSize, ReadCallback_1414B0240 pfnCallback);   // 0x00000001414B2940

// Read completion: clears the finished report, moves the queued one in and, if there is one, starts the next read.
// 0x00000001414B0240
void sub_00000001414B0240(void* pContext, void* pResult, int nId)
{
    if (sub_00000001414B7460())
        return;
    Entry_1414B1490* pEntry = sub_00000001414B1490(nId);
    if (pEntry)
    {
        if (Report_1414B0240* pDone = pEntry->pCurrent)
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
            if (sub_00000001414B14F0(pEntry->nVendorId, pEntry->nProductId))
                nSize = 0x30;
            sub_00000001414B2940(pEntry->nId, pEntry->pCurrent, nSize, sub_00000001414B0240);
        }
    }
    sub_00000001414B7490();
}
