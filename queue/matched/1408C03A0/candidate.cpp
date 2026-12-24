struct D2UnknownStrc
{
    char unk0x000[0x2A0];
    int n2A0;                              // 0x2A0
    char unk0x2A4[0x334 - 0x2A4];
    int n334;                              // 0x334
};

// 0x00000001408C03A0
bool sub_00000001408C03A0(D2UnknownStrc* pThis)
{
    return !pThis->n334 || !pThis->n2A0;
}
