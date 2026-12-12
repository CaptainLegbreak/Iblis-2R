void sub_00000001403AD3B0(void* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x00000001403AD3B0

struct sub_00000001403B8460Pair { void* pFirst; void* pSecond; };

struct sub_00000001403B8460Strc
{
    void* pUnk0;
    sub_00000001403B8460Pair** ppPair;
    void** ppThird;
    void* pFourth;
};

// 0x00000001403B8460
void sub_00000001403B8460(sub_00000001403B8460Strc* p)
{
    sub_00000001403B8460Pair* pPair = *p->ppPair;
    sub_00000001403AD3B0(pPair->pFirst, pPair->pSecond, *p->ppThird, p->pFourth);
}
