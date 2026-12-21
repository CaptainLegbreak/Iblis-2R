struct D2UnknownInnerStrc
{
    char unk0x000[0x18];
    int n18;                                // 0x18
};

struct D2Local_141438E00
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

// 0x0000000141438E00
int sub_0000000141438E00(D2Local_141438E00* pThis, const int* pIndex)
{
    if (*pIndex <= 0 && pThis->pInner)
        return pThis->pInner->n18;
    return -1;
}
