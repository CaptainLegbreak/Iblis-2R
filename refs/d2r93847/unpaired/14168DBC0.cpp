// Runs 0x141690700 and returns the int it wrote through the fifth argument.

int sub_0000000141690700(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult);   // 0x0000000141690700

// 0x000000014168DBC0
int sub_000000014168DBC0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int* pResult)
{
    sub_0000000141690700(pArg1, pArg2, pArg3, pArg4, pResult);
    return *pResult;
}
