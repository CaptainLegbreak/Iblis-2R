struct Part_140A03020
{
    int nCount;                             // 0x00
    char pad0x04[0x2C];
};

struct Writer_140A03020
{
    void* pContext;                         // 0x00
    int nError;                             // 0x08
    char pad0x0C[0x0C];
    Part_140A03020 aParts[2];               // 0x18
};

int sub_0000000140A02890(Part_140A03020* pPart, void* pData, int nOffset, int nCount, int nFlags, void* pContext);   // 0x0000000140A02890

// Writes both parts when nTotal is their combined count; the first error is kept in nError and stops later calls.
// 0x0000000140A03020
void sub_0000000140A03020(Writer_140A03020* pWriter, int nFlags, int nTotal, void* pData)
{
    if (pWriter->nError)
        return;

    Part_140A03020* pFirst = &pWriter->aParts[0];
    Part_140A03020* pSecond = pFirst + 1;
    int nFirst = pFirst->nCount;
    int nSecond = pSecond->nCount;
    if (nTotal != nSecond + nFirst)
        return;

    void* pContext = pWriter->pContext;
    int nResult = sub_0000000140A02890(pFirst, pData, nSecond, nFirst, nFlags, pContext);
    if (!nResult)
        nResult = sub_0000000140A02890(pSecond, pData, 0, nSecond, nFlags, pContext);
    if (nResult)
        pWriter->nError = nResult;
}
