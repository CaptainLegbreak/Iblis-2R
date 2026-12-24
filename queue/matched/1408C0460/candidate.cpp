struct D2UnknownStrc
{
    char unk0x000[0x278];
    int n278;                              // 0x278
    char unk0x27C[0x314 - 0x27C];
    int n314;                              // 0x314
};

// 0x00000001408C0460
bool sub_00000001408C0460(D2UnknownStrc* pThis)
{
    return !pThis->n314 || !pThis->n278;
}
