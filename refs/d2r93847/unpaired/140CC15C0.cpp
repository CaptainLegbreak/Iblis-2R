// Forwards its four arguments to 0x140CC14F0 with the global block 0x1434F0860 as the fifth.

struct sub_0000000140CC15C0_Block
{
    char _unk0x00[0x08];
};

extern sub_0000000140CC15C0_Block g_00000001434F0860;   // 0x00000001434F0860
int sub_0000000140CC14F0(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* pBlock);   // 0x0000000140CC14F0

// 0x0000000140CC15C0
int sub_0000000140CC15C0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000140CC14F0(pArg0, pArg1, pArg2, pArg3, &g_00000001434F0860);
}
