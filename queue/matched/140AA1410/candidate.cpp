// Initializes a record: owner pointer, two zeroed counters, then sub_0000000140AA1BC0(pRec, 0); returns the record.
struct SocketArray_140ACA350
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};

void sub_0000000140AA1BC0(SocketArray_140ACA350* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0

// 0x0000000140AA1410
SocketArray_140ACA350* sub_0000000140AA1410(SocketArray_140ACA350* pRec, void* pOwner)
{
    pRec->pOwner = pOwner;
    pRec->nUnk8 = 0;
    pRec->nUnk10 = 0;
    sub_0000000140AA1BC0(pRec, 0);
    return pRec;
}
