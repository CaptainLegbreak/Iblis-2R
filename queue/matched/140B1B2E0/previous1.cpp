// Initializes a record: owner pointer, two zeroed counters, then sub_0000000140B1BA90(pRec, 0); returns the record.
struct Rec140B1B2E0
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};

void sub_0000000140B1BA90(Rec140B1B2E0* pRec, int nValue);   // 0x0000000140B1BA90

// 0x0000000140B1B2E0
Rec140B1B2E0* sub_0000000140B1B2E0(Rec140B1B2E0* pRec, void* pOwner)
{
    pRec->pOwner = pOwner;
    pRec->nUnk8 = 0;
    pRec->nUnk10 = 0;
    sub_0000000140B1BA90(pRec, 0);
    return pRec;
}
