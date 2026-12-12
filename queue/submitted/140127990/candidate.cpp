struct sub_0000000140127990_Args
{
    void* pArg1;                            // 0x00
    void* pArg2;                            // 0x08
    void* pArg3;                            // 0x10
};

// 0x0000000140127890
int sub_0000000140127890(void* pArg1, void* pArg2, unsigned int* pKind, void* pArg3);

// 0x0000000140127990
int sub_0000000140127990(void* pUnused, unsigned int* pKind, sub_0000000140127990_Args* pArgs)
{
    if (pKind && *pKind == 1 && sub_0000000140127890(pArgs->pArg1, pArgs->pArg2, pKind, pArgs->pArg3))
    {
        return 1;
    }
    return 0;
}
