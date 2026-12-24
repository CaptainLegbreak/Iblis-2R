// Builds a record from a (pointer, count) pair: zeroes every field, stores the result of 0x1402DCFB0 for the count
// at +0x08 and the pair's pointer at +0x10.
struct Pair_140ED7F60
{
    void* pData;
    int nCount;                                 // 0x08
    int nUnk0C;
};
struct Record_140ED7F60
{
    int nUnk00;
    void* pResult;                              // 0x08
    void* pData;                                // 0x10
    void* apUnk18[7];
    int nUnk50;
    void* pUnk58;
    void* pUnk60;
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
// iblis: differs called here with the count sign-extended in rcx

// 0x0000000140ED7F60
Record_140ED7F60* sub_0000000140ED7F60(Record_140ED7F60* pRecord, const Pair_140ED7F60& tSource)
{
    Pair_140ED7F60 tPair = tSource;
    pRecord->nUnk00 = 0;
    pRecord->pResult = nullptr;
    pRecord->pData = nullptr;
    for (int i = 0; i < 7; ++i)
        pRecord->apUnk18[i] = nullptr;
    pRecord->nUnk50 = 0;
    pRecord->pUnk58 = nullptr;
    pRecord->pUnk60 = nullptr;
    void* pResult = sub_00000001402DCFB0(reinterpret_cast<void*>(static_cast<long long>(tPair.nCount)));
    Pair_140ED7F60 tAgain = tSource;
    pRecord->pResult = pResult;
    pRecord->pData = tAgain.pData;
    return pRecord;
}
