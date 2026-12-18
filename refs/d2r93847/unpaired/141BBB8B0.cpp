void sub_0000000141BCACC0(void* pMemory, unsigned long long nSize);   // 0x0000000141BCACC0
void sub_00000001412DF008(void* pMemory);   // 0x00000001412DF008

// 0x0000000141BBB8B0
void sub_0000000141BBB8B0(void* pMemory, unsigned long long nCount, unsigned long long nElementSize)
{
    if (pMemory)
    {
        sub_0000000141BCACC0(pMemory, nCount * nElementSize);
        sub_00000001412DF008(pMemory);
    }
}
