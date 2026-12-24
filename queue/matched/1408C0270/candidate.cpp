struct D2UnknownStrc
{
    char unk0x00[0x368];
    int n368;                               // 0x368
    char unk0x36C[0x3EC - 0x36C];
    int n3EC;                               // 0x3EC
};

// 0x00000001408C0270
bool sub_00000001408C0270(D2UnknownStrc* pThis)
{
    return !pThis->n3EC || !pThis->n368;
}
