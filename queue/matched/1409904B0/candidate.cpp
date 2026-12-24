struct Part_140990410
{
    int nCount;                             // 0x00
    char pad0x04[0x2C];
};

struct Writer_140990410
{
    void* pContext;                         // 0x00
    int nError;                             // 0x08
    char pad0x0C[0x0C];
    Part_140990410 aParts[2];               // 0x18
};

int sub_000000014098FC80(Part_140990410* pPart, void* pData, int nOffset, int nCount, int nFlags, void* pContext);   // 0x000000014098FC80

// Writes both parts when nTotal is their combined count; the first error is kept in nError and stops later calls.
// 0x00000001409904B0
void sub_00000001409904B0(Writer_140990410* pWriter, int nTotal, void* pData)
{
    if (pWriter->nError)
        return;

    Part_140990410* pFirst = &pWriter->aParts[0];
    Part_140990410* pSecond = pFirst + 1;
    int nFirst = pFirst->nCount;
    int nSecond = pSecond->nCount;
    if (nTotal != nSecond + nFirst)
        return;

    void* pContext = pWriter->pContext;
    int nResult = sub_000000014098FC80(pFirst, pData, 0, nFirst, 0, pContext);
    if (!nResult)
        nResult = sub_000000014098FC80(pSecond, pData, nFirst, nSecond, 0, pContext);
    if (nResult)
        pWriter->nError = nResult;
}
