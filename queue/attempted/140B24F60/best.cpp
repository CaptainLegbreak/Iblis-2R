// Initializes a record: owner pointer, two zeroed counters, then sub_00000001400E4190(pRec, 0); returns the record.
struct Rec140B24F60
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};

void sub_00000001400E4190(Rec140B24F60* pRec, int nValue);   // 0x00000001400E4190

// 0x0000000140B24F60
Rec140B24F60* sub_0000000140B24F60(Rec140B24F60* pRec, void* pOwner)
{
    pRec->pOwner = pOwner;
    pRec->nUnk8 = 0;
    pRec->nUnk10 = 0;
    sub_00000001400E4190(pRec, 0);
    return pRec;
}
