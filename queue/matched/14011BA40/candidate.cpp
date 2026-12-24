// argument 5 of sub_000000014024CFD0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Record_14011BA40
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

void sub_000000014024CFD0(Record_14011BA40* pRecord, int* pKind, int* pIndex, int* pValue, int nUnused);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes

// Returns 6 without a record; a kind-0 record is resolved through the lookup, which may rewrite the kind it returns.
// 0x000000014011BA40
int sub_000000014011BA40(Record_14011BA40* pRecord)
{
    if (!pRecord)
        return 6;
    int nKind = pRecord->nKind;
    int nIndex = pRecord->nIndex;
    int nValue = (unsigned int)nKind <= 1 && pRecord->pOverride ? pRecord->nOverride : pRecord->nDefault;
    if (nKind == 0)
    {
        sub_000000014024CFD0(pRecord, &nKind, &nIndex, &nValue, 0);
        return nKind;
    }
    return nKind;
}
