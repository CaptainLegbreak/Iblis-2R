struct D2UnknownStrc
{
    char unk0x000[0x538];
    int n538;                              // 0x538
    char unk0x53C[0x5D4 - 0x53C];
    int n5D4;                              // 0x5D4
};

// 0x0000000140931CF0
bool sub_0000000140931CF0(D2UnknownStrc* pThis)
{
    return !pThis->n5D4 || !pThis->n538;
}
