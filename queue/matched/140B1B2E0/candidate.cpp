// Initializes a record: owner pointer, two zeroed counters, then sub_0000000140B1BA90(pRec, 0); returns the record.
struct SocketArray_140B44310
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};

void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90

// 0x0000000140B1B2E0
SocketArray_140B44310* sub_0000000140B1B2E0(SocketArray_140B44310* pRec, void* pOwner)
{
    pRec->pOwner = pOwner;
    pRec->nUnk8 = 0;
    pRec->nUnk10 = 0;
    sub_0000000140B1BA90(pRec, 0);
    return pRec;
}
