struct sub_0000000140858A60_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_000000014079E310(void* pFirst);   // 0x000000014079E310
void sub_000000014079D200(void* pSecond);   // 0x000000014079D200

// 0x0000000140858A60
void sub_0000000140858A60(void* pMemory)
{
    sub_0000000140858A60_Pair* pPair = (sub_0000000140858A60_Pair*)pMemory;
    sub_000000014079E310(pPair->pFirst);
    sub_000000014079D200(pPair->pSecond);
    pPair->pFirst = nullptr;
    pPair->pSecond = nullptr;
}
