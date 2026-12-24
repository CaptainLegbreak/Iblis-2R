// Initializes a record: owner pointer, two zeroed counters, then Reset(pRec, 0); returns the record.
struct Array_1400CCB80
{
    void* pOwner;          // +0x00
    long long nUnk8;       // +0x08
    long long nUnk10;      // +0x10
};

void Reset(Array_1400CCB80* pArray, unsigned int nMinCapacity);   // 0x00000001400CCB80

// 0x0000000140AAAF60
Array_1400CCB80* sub_0000000140AAAF60(Array_1400CCB80* pRec, void* pOwner)
{
    pRec->pOwner = pOwner;
    pRec->nUnk8 = 0;
    pRec->nUnk10 = 0;
    Reset(pRec, 0);
    return pRec;
}
