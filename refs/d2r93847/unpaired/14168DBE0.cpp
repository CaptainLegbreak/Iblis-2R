// Runs 0x1416912B0 and returns the int it wrote through the fifth argument.

int sub_00000001416912B0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult);   // 0x00000001416912B0

// 0x000000014168DBE0
int sub_000000014168DBE0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult)
{
    sub_00000001416912B0(pArg1, pArg2, pArg3, pArg4, pResult);
    return *pResult;
}
