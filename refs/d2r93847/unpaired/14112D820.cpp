// Forwards its arguments to 0x14112BF40 with false inserted as the fourth.

int sub_000000014112BF40(void* pArg0, void* pArg1, void* pArg2, bool bFlag, void* pArg3);   // 0x000000014112BF40

// 0x000000014112D820
int sub_000000014112D820(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014112BF40(pArg0, pArg1, pArg2, false, pArg3);
}
