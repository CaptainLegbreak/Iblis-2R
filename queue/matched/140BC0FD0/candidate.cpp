struct D2UnknownInnerStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

struct D2UnknownKeyStrc
{
    int n0;                                 // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

struct D2UnknownStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

// 0x0000000140BC0FD0
bool sub_0000000140BC0FD0(D2UnknownStrc* pThis, D2UnknownKeyStrc* pKey, int nValue)
{
    return pThis->p8 == pKey->pInner->p8 && pKey->n0 == nValue;
}
