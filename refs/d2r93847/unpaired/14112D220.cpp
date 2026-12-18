// Forwards its arguments to 0x14112BF40 with 2 inserted as the fourth.

int sub_000000014112BF40(void* pArg0, void* pArg1, void* pArg2, int nMode, void* pArg3);   // 0x000000014112BF40

// 0x000000014112D220
int sub_000000014112D220(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014112BF40(pArg0, pArg1, pArg2, 2, pArg3);
}
