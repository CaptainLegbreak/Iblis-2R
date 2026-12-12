struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};

struct D2UnknownStrc
{
    char unk0x00[0x58];
    D2UnknownInnerStrc* pInner;             // 0x58
};

// 0x0000000140AD3BF0
bool sub_0000000140AD3BF0(D2UnknownStrc* pThis)
{
    D2UnknownInnerStrc* pInner = pThis->pInner;
    int nValue = !pInner ? 0 : pInner->n8;
    return nValue == 1;
}
