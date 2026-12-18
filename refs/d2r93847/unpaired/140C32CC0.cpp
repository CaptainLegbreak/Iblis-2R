struct sub_0000000140C32CC0_Pair
{
    sub_0000000140C32CC0_Pair() : pFirst(nullptr), nSecond(0)
    {
    }

    void* pFirst;
    unsigned long long nSecond;
};

void* sub_0000000140C35630(void* pArg1, void* pArg2, void* pArg3, sub_0000000140C32CC0_Pair* pPair, void* pArg4);   // 0x0000000140C35630

// 0x0000000140C32CC0
void* sub_0000000140C32CC0(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    sub_0000000140C32CC0_Pair tPair;
    return sub_0000000140C35630(pArg1, pArg2, pArg3, &tPair, pArg4);
}
