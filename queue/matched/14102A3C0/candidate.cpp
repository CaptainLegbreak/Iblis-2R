struct D2UnknownStrc
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
};

// 0x000000014102A3C0
D2UnknownStrc* sub_000000014102A3C0(D2UnknownStrc* pThis, void* pArg1, void* pArg2, int nArg3)
{
    pThis->p10 = pArg1;
    pThis->p00 = nullptr;
    pThis->p08 = nullptr;
    pThis->p18 = pArg2;
    pThis->n20 = nArg3;
    return pThis;
}
