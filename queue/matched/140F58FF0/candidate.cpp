struct D2UnknownStrc
{
    char unk0x000[0x58];
    int n58;                                // 0x58
    char unk0x05C[0x100 - 0x5C];
    int n100;                               // 0x100
    char unk0x104;                          // 0x104
    char b105;                              // 0x105
};

// 0x0000000140F58FF0
int sub_0000000140F58FF0(D2UnknownStrc* pThis)
{
    if (pThis->n100 != 3 && pThis->n58 == 0x22)
        return 0;
    return 2;
}
