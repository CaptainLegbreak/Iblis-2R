// Forwards its four arguments to 0x14115B240 with a null fifth and a zero sixth.

int sub_000000014115B240(void* pArg0, void* pArg1, void* pArg2, void* pArg3, void* pArg4, int nArg5);   // 0x000000014115B240

// 0x000000014115B220
int sub_000000014115B220(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014115B240(pArg0, pArg1, pArg2, pArg3, nullptr, 0);
}
