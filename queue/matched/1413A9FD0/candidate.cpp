struct D2UnknownInnerStrc
{
    char unk0x000[0x18];
    int n18;                                // 0x18
};

struct D2Local_1413A9FD0
{
    void* p0;                               // 0x00
    D2UnknownInnerStrc* pInner;             // 0x08
};

// 0x00000001413A9FD0
int sub_00000001413A9FD0(D2Local_1413A9FD0* pThis, const int* pIndex)
{
    if (*pIndex <= 0 && pThis->pInner)
        return pThis->pInner->n18;
    return -1;
}
