// Runs 0x141691570 and returns the int it wrote through the fifth argument.

int sub_0000000141691570(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult);   // 0x0000000141691570

// 0x000000014168DC00
int sub_000000014168DC00(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult)
{
    sub_0000000141691570(pArg1, pArg2, pArg3, pArg4, pResult);
    return *pResult;
}
