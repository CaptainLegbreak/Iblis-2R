struct D2Pair1409A5470Strc
{
    long long n0;                       // 0x00
    long long n8;                       // 0x08
};

struct D2Holder1409A5470Strc
{
    void* p0;                           // 0x00
    D2Pair1409A5470Strc* pPair;         // 0x08
};

// 0x00000001409A5470
long long sub_00000001409A5470(void* pUnused, D2Holder1409A5470Strc** ppHolder)
{
    D2Pair1409A5470Strc* pPair = (*ppHolder)->pPair;
    pPair->n0 = 10;
    return pPair->n8 = 0;
}
