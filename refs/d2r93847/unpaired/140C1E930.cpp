struct sub_0000000140C1E930_Pair
{
    sub_0000000140C1E930_Pair() : pFirst(nullptr), nSecond(0)
    {
    }

    void* pFirst;
    unsigned long long nSecond;
};

void* sub_0000000140C1F2B0(void* pArg1, void* pArg2, void* pArg3, sub_0000000140C1E930_Pair* pPair, void* pArg4);   // 0x0000000140C1F2B0

// 0x0000000140C1E930
void* sub_0000000140C1E930(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    sub_0000000140C1E930_Pair tPair;
    return sub_0000000140C1F2B0(pArg1, pArg2, pArg3, &tPair, pArg4);
}
