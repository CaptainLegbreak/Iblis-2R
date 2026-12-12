struct D2UnknownStrc
{
    char unk0x000[0x538];
    int n538;                              // 0x538
    char unk0x53C[0x5CC - 0x53C];
    int n5CC;                              // 0x5CC
};

// 0x0000000140931C30
bool sub_0000000140931C30(D2UnknownStrc* pThis)
{
    return !pThis->n5CC || !pThis->n538;
}
