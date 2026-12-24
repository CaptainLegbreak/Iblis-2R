struct D2UnknownInnerStrc
{
    char unk0x00[0x0A];
    unsigned char b0A;                      // 0x0A
};

struct D2Local_140C39750
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
    D2UnknownInnerStrc* pInner;             // 0x10
};

// 0x0000000140C39750
bool sub_0000000140C39750(D2Local_140C39750* pThis)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    int nValue = pInner ? pInner->b0A : 0;
    return nValue != 0;
}
