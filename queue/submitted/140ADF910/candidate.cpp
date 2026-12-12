struct D2UnknownInnerStrc
{
    char unk0x000[0x08];
    int n08;                                // 0x08
    char unk0x00C[0x14 - 0x0C];
    int n14;                                // 0x14
    char unk0x018[0x84 - 0x18];
    unsigned char n84[1];                   // 0x84
};

struct D2UnknownStrc
{
    char unk0x000[0x50];
    D2UnknownInnerStrc* pInner;             // 0x50
};

// 0x0000000140ADF910
int sub_0000000140ADF910(D2UnknownStrc* pThis, int nValue)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    return pInner->n84[nValue - pInner->n14] - pInner->n08;
}
