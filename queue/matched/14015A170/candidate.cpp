struct D2UnknownStrc
{
    int n0;                                 // 0x00
    int n4;                                 // 0x04
    int n8;                                 // 0x08
    int nC;                                 // 0x0C
};

// 0x000000014015A170
D2UnknownStrc* sub_000000014015A170(D2UnknownStrc* pThis)
{
    pThis->n0 = -1;
    pThis->n4 = 0;
    pThis->nC = 0;
    pThis->n8 = -1;
    return pThis;
}
