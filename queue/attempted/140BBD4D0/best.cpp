// 0x0000000140BBD4D0  updates a counter from a tagged header word stored before an item

union sub_0000000140BBD4D0_Header
{
    unsigned long long nValue;
    struct
    {
        unsigned long long bFirst : 1;
        unsigned long long bSecond : 1;
    };
};

struct sub_0000000140BBD4D0_Counter
{
    int nState;     // 0x00
    int nCount;     // 0x04
};

// 0x0000000140BBD4D0
void sub_0000000140BBD4D0(void* pItem, unsigned long long nKey, void* pUnused, sub_0000000140BBD4D0_Counter* pCounter)
{
    const sub_0000000140BBD4D0_Header* pHeader = reinterpret_cast<const sub_0000000140BBD4D0_Header*>(pItem) - 1;
    unsigned long long nHeader = pHeader->nValue;
    int nPrevious = pCounter->nState;
    pCounter->nState = pHeader->bFirst;
    int nAdjust = nPrevious != (int)pHeader->bSecond ? -1 : 0;
    int nMiss = nAdjust - 1;
    pCounter->nCount += nKey == (nHeader & ~3ull) ? nAdjust : nMiss;
}
