struct Unk140B9FF30
{
    char unk0x00[0x1CB];
    bool b1CB;                              // 0x1CB
};

int sub_0000000140B80FF0(Unk140B9FF30* pThis, int nFlag, void* pArg3, void* pArg4);   // 0x0000000140B80FF0

// 0x0000000140B9FF30
int sub_0000000140B9FF30(Unk140B9FF30* pThis, int nUnused, void* pArg3, void* pArg4)
{
    if (pArg4 && !pThis->b1CB)
        return sub_0000000140B80FF0(pThis, 1, pArg3, pArg4);
    return 0;
}
