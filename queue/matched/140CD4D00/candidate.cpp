struct D2UnknownInnerStrc
{
    char unk0x00[0x0A];
    unsigned char b0A;                      // 0x0A
};

struct D2Local_140CD4D00
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
    D2UnknownInnerStrc* pInner;             // 0x10
};

// 0x0000000140CD4D00
bool sub_0000000140CD4D00(D2Local_140CD4D00* pThis)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    int nValue = pInner ? pInner->b0A : 0;
    return nValue != 0;
}
