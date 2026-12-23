// argument 5 of sub_0000000140293F90 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Record_140140E60
{
    int nKind;          // 0x00
    int nIndex;         // 0x04
    char aUnk08[0x04];
    int nDefault;       // 0x0C
    char aUnk10[0x30];
    void* pOverride;    // 0x40
    char aUnk48[0x10];
    int nOverride;      // 0x58
};

void sub_0000000140293F90(Record_140140E60* pRecord, int* pKind, int* pIndex, int* pValue, int nUnused);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes

// Returns 6 without a record; a kind-0 record is resolved through the lookup, which may rewrite the kind it returns.
// 0x0000000140140E60
int sub_0000000140140E60(Record_140140E60* pRecord)
{
    if (!pRecord)
        return 6;
    int nKind = pRecord->nKind;
    int nIndex = pRecord->nIndex;
    int nValue = (unsigned int)nKind <= 1 && pRecord->pOverride ? pRecord->nOverride : pRecord->nDefault;
    if (nKind == 0)
    {
        sub_0000000140293F90(pRecord, &nKind, &nIndex, &nValue, 0);
        return nKind;
    }
    return nKind;
}
