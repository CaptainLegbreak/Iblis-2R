struct Unk140CB4BD0
{
    char unk0x000[0x534];
    char a534[0x898 - 0x534];               // 0x534
    char a898[0x10];                        // 0x898
    char a8A8[0x10];                        // 0x8A8
    int nMode;                              // 0x8B8
};

// 0x0000000140CB4BD0
char* sub_0000000140CB4BD0(Unk140CB4BD0* pThis)
{
    switch (pThis->nMode)
    {
    case 1:
        return pThis->a898;
    case 2:
        return pThis->a8A8;
    default:
        return pThis->a534;
    }
}
