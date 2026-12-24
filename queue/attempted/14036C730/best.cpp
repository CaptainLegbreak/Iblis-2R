void sub_00000001403616A0(void* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x00000001403616A0

struct sub_000000014036C730Pair { void* pFirst; void* pSecond; };

struct sub_000000014036C730Strc
{
    void* pUnk0;
    sub_000000014036C730Pair** ppPair;
    void** ppThird;
    void* pFourth;
};

// 0x000000014036C730
void sub_000000014036C730(sub_000000014036C730Strc* p)
{
    sub_000000014036C730Pair* pPair = *p->ppPair;
    sub_00000001403616A0(pPair->pFirst, pPair->pSecond, *p->ppThird, p->pFourth);
}
