struct D2UnknownStrc
{
    char unk0x00[0x278];
    int n278;                               // 0x278
    char unk0x27C[0x30C - 0x27C];
    int n30C;                               // 0x30C
};

// 0x00000001408C0290
bool sub_00000001408C0290(D2UnknownStrc* pThis)
{
    return !pThis->n30C || !pThis->n278;
}
