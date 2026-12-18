struct sub_0000000140C3AB60_Pair
{
    sub_0000000140C3AB60_Pair() : pFirst(nullptr), nSecond(0)
    {
    }

    void* pFirst;
    unsigned long long nSecond;
};

void* sub_0000000140C3C150(void* pArg1, void* pArg2, void* pArg3, sub_0000000140C3AB60_Pair* pPair, void* pArg4);   // 0x0000000140C3C150

// 0x0000000140C3AB60
void* sub_0000000140C3AB60(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    sub_0000000140C3AB60_Pair tPair;
    return sub_0000000140C3C150(pArg1, pArg2, pArg3, &tPair, pArg4);
}
