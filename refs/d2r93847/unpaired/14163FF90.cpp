void sub_000000014163FC70(void* pBlock, void* pArg1, void* pArg2);   // 0x000000014163FC70

// 0x000000014163FF90
void* sub_000000014163FF90(void* pArg1, void* pArg2, unsigned long long nAddress)
{
    void* pBlock = (void*)((nAddress + 0x3F) & ~0x3Full);
    sub_000000014163FC70(pBlock, pArg1, pArg2);
    return pBlock;
}
