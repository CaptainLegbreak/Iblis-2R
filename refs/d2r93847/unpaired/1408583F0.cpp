struct sub_00000001408583F0_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_000000014079E310(void* pFirst);   // 0x000000014079E310
void sub_000000014079D200(void* pSecond);   // 0x000000014079D200

// 0x00000001408583F0
void sub_00000001408583F0(void* pMemory)
{
    sub_00000001408583F0_Pair* pPair = (sub_00000001408583F0_Pair*)pMemory;
    sub_000000014079E310(pPair->pFirst);
    sub_000000014079D200(pPair->pSecond);
    pPair->pFirst = nullptr;
    pPair->pSecond = nullptr;
}
