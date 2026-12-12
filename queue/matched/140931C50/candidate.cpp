struct D2UnknownStrc
{
    char unk0x000[0x520];
    int n520;                              // 0x520
    char unk0x524[0x5B4 - 0x524];
    int n5B4;                              // 0x5B4
};

// 0x0000000140931C50
bool sub_0000000140931C50(D2UnknownStrc* pThis)
{
    return !pThis->n5B4 || !pThis->n520;
}
