struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    short nPacked;                          // 0x08
    char unk0x0A[2];
    int nLength;                            // 0x0C
};

struct D2UnknownStrc
{
    char unk0x00[0x48];
    D2UnknownInnerStrc* pInner;             // 0x48
};

// 0x0000000140AE0480
long long sub_0000000140AE0480(D2UnknownStrc* pThis)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    int nResult;
    if (pInner->nPacked >= 0)
        nResult = pInner->nPacked >> 5;
    else
        nResult = pInner->nLength;
    return nResult;
}
