typedef long long (*sub_0000000140FC6F10_Callback)(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5, void* pArg6);

struct sub_0000000140FC6F10_Args
{
    void* pArg0;
    void* pPad08;
    void* pArg1;
    void* pPad18;
    void* pArg2;
    void* pPad28;
    void* pArg3;
    void* pPad38;
    int nArg4;
    int nPad44;
    void* pPad48;
    int nArg5;
    int nPad54;
    void* pPad58;
    void* pArg6;
};

// 0x0000000140FC6F10
long long sub_0000000140FC6F10(sub_0000000140FC6F10_Args* pArgs, void* pUnused, sub_0000000140FC6F10_Callback pfnCallback)
{
    return pfnCallback(pArgs->pArg0, pArgs->pArg1, pArgs->pArg2, pArgs->pArg3, pArgs->nArg4, pArgs->nArg5, pArgs->pArg6);
}
