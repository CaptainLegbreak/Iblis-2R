struct D2UnknownStrc
{
    char unk0x000[0x278];
    int n278;                              // 0x278
    char unk0x27C[0x31C - 0x27C];
    int n31C;                              // 0x31C
};

// 0x00000001408C0400
bool sub_00000001408C0400(D2UnknownStrc* pThis)
{
    return !pThis->n31C || !pThis->n278;
}
