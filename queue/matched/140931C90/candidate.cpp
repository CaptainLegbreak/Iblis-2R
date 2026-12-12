struct D2UnknownStrc
{
    char unk0x000[0x538];
    int n538;                              // 0x538
    char unk0x53C[0x5DC - 0x53C];
    int n5DC;                              // 0x5DC
};

// 0x0000000140931C90
bool sub_0000000140931C90(D2UnknownStrc* pThis)
{
    return !pThis->n5DC || !pThis->n538;
}
