struct D2UnknownStrc
{
    char unk0x000[0x278];
    int n278;                              // 0x278
    char unk0x27C[0x31C - 0x27C];
    int n31C;                              // 0x31C
};

// 0x0000000140931C70
bool sub_0000000140931C70(D2UnknownStrc* pThis)
{
    return !pThis->n31C || !pThis->n278;
}
