struct D2UnknownInnerStrc
{
    char unk0x000[0x2B8];
    int n2B8;                               // 0x2B8
};

struct D2Local_140FB1590
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

// 0x0000000140FB1590
int sub_0000000140FB1590(D2Local_140FB1590* pThis)
{
    if (pThis && pThis->pInner)
        return pThis->pInner->n2B8;
    return 0;
}
