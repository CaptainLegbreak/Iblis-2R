struct D2UnknownStrc
{
    char unk0x000[0x2A0];
    int n2A0;                              // 0x2A0
    char unk0x2A4[0x334 - 0x2A4];
    int n334;                              // 0x334
};

// 0x0000000140931C10
bool sub_0000000140931C10(D2UnknownStrc* pThis)
{
    return !pThis->n334 || !pThis->n2A0;
}
