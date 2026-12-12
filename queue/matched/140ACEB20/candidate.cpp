void sub_0000000140AE4F00(void* pTarget, void* pArg1, void* pArg2, void* pArg3, bool bFlag, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140AE4F00

struct Forwarder_140ACEB20
{
    char _pad00[0x08];
    void* pTarget;                  // 0x08
    bool bFlag;                     // 0x10
};

// 0x0000000140ACEB20
void sub_0000000140ACEB20(Forwarder_140ACEB20* pForwarder, void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6)
{
    sub_0000000140AE4F00(pForwarder->pTarget, pArg1, pArg2, pArg3, pForwarder->bFlag, pArg4, pArg5, pArg6);
}
