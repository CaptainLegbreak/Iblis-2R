// Builds a record from a (pointer, count) pair: zeroes every field, stores the result of 0x1403264A0 for the count
// at +0x08 and the pair's pointer at +0x10.
struct Pair_140F5C290
{
    void* pData;
    int nCount;                                 // 0x08
    int nUnk0C;
};
struct Record_140F5C290
{
    int nUnk00;
    void* pResult;                              // 0x08
    void* pData;                                // 0x10
    void* apUnk18[7];
    int nUnk50;
    void* pUnk58;
    void* pUnk60;
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
// iblis: differs called here with the count sign-extended in rcx

// 0x0000000140F5C290
Record_140F5C290* sub_0000000140F5C290(Record_140F5C290* pRecord, const Pair_140F5C290& tSource)
{
    Pair_140F5C290 tPair = tSource;
    pRecord->nUnk00 = 0;
    pRecord->pResult = nullptr;
    pRecord->pData = nullptr;
    for (int i = 0; i < 7; ++i)
        pRecord->apUnk18[i] = nullptr;
    pRecord->nUnk50 = 0;
    pRecord->pUnk58 = nullptr;
    pRecord->pUnk60 = nullptr;
    void* pResult = sub_00000001403264A0(reinterpret_cast<void*>(static_cast<long long>(tPair.nCount)));
    Pair_140F5C290 tAgain = tSource;
    pRecord->pResult = pResult;
    pRecord->pData = tAgain.pData;
    return pRecord;
}
