struct D2UnknownInnerStrc
{
    char unk0x000[0x2B8];
    int n2B8;                               // 0x2B8
};

struct D2Local_141035860
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

// 0x0000000141035860
int sub_0000000141035860(D2Local_141035860* pThis)
{
    if (pThis && pThis->pInner)
        return pThis->pInner->n2B8;
    return 0;
}
