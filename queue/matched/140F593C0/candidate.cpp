struct D2UnknownStrc
{
    char unk0x000[0x58];
    int n58;                                // 0x58
    char unk0x05C[0x100 - 0x5C];
    int n100;                               // 0x100
    char unk0x104;                          // 0x104
    char b105;                              // 0x105
    char b106;                              // 0x106
    char b107;                              // 0x107
    char b108;                              // 0x108
};

// 0x0000000140F593C0
int sub_0000000140F593C0(D2UnknownStrc* pThis)
{
    if (pThis->n58 == 0x22)
        return pThis->b106 == 0;
    return 2;
}
