struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

struct D2Local_14122C630
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

void Forward(D2UnknownInnerStrc** ppInner);   // 0x0000000140A6CB10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x000000014122C630
void sub_000000014122C630(D2Local_14122C630* pThis)
{
    if (pThis->pInner && pThis->pInner->p8)
        Forward(&pThis->pInner);
}
