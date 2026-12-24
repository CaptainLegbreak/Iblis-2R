struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

struct D2Local_1411A7DC0
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

void Forward(D2UnknownInnerStrc** ppInner);   // 0x00000001409F2E00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001411A7DC0
void sub_00000001411A7DC0(D2Local_1411A7DC0* pThis)
{
    if (pThis->pInner && pThis->pInner->p8)
        Forward(&pThis->pInner);
}
