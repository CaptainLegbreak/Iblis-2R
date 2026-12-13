// 0x0000000140FD54F0  calls a callback with six fields of an argument record

struct sub_0000000140FD54F0_Args
{
    void* pArg1;        // 0x00
    void* pUnused08;    // 0x08
    void* pArg2;        // 0x10
    void* pUnused18;    // 0x18
    void* pArg3;        // 0x20
    void* pUnused28;    // 0x28
    int nArg4;          // 0x30
    int nUnused34;      // 0x34
    void* pUnused38;    // 0x38
    void* pArg5;        // 0x40
    void* pUnused48;    // 0x48
    void* pArg6;        // 0x50
};

typedef void (*sub_0000000140FD54F0_Callback)(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);

// 0x0000000140FD54F0
void sub_0000000140FD54F0(const sub_0000000140FD54F0_Args* pArgs, void* pUnused, sub_0000000140FD54F0_Callback pfnCallback)
{
    pfnCallback(pArgs->pArg1, pArgs->pArg2, pArgs->pArg3, pArgs->nArg4, pArgs->pArg5, pArgs->pArg6);
}
