struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

struct D2UnknownStrc
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

void sub_0000000140A6CB10(D2UnknownInnerStrc** ppInner);   // 0x0000000140A6CB10

// 0x000000014122C630
void sub_000000014122C630(D2UnknownStrc* pThis)
{
    if (pThis->pInner && pThis->pInner->p8)
        sub_0000000140A6CB10(&pThis->pInner);
}
