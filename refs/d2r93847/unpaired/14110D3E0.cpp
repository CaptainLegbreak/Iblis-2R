// Forwards its arguments to 0x14110D1C0 with true inserted as the fourth.

int sub_000000014110D1C0(void* pArg0, void* pArg1, void* pArg2, bool bFlag, void* pArg3);   // 0x000000014110D1C0

// 0x000000014110D3E0
int sub_000000014110D3E0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014110D1C0(pArg0, pArg1, pArg2, true, pArg3);
}
