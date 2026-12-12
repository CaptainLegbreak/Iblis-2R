struct D2UnknownStrc
{
    char unk0x00[0x368];
    int n368;                               // 0x368
    char unk0x36C[0x3EC - 0x36C];
    int n3EC;                               // 0x3EC
};

// 0x0000000140931AE0
bool sub_0000000140931AE0(D2UnknownStrc* pThis)
{
    return !pThis->n3EC || !pThis->n368;
}
