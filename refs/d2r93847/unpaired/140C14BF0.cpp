struct sub_0000000140C14BF0_Pair
{
    sub_0000000140C14BF0_Pair() : pFirst(nullptr), nSecond(0)
    {
    }

    void* pFirst;
    unsigned long long nSecond;
};

void* sub_0000000140C16F80(void* pArg1, void* pArg2, void* pArg3, sub_0000000140C14BF0_Pair* pPair, void* pArg4);   // 0x0000000140C16F80

// 0x0000000140C14BF0
void* sub_0000000140C14BF0(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    sub_0000000140C14BF0_Pair tPair;
    return sub_0000000140C16F80(pArg1, pArg2, pArg3, &tPair, pArg4);
}
