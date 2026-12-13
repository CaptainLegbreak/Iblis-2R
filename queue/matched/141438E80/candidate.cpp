struct sub_0000000141438E80Buf
{
    void* pCur;
    void* pBegin;
    char pad10[0xC];
    int n1C;
};

struct sub_0000000141438E80Strc
{
    void* p0;
    sub_0000000141438E80Buf* pBuf;
};

// 0x0000000141438E80
void sub_0000000141438E80(sub_0000000141438E80Strc* p, const int* pCount)
{
    if (*pCount > 0)
        return;
    sub_0000000141438E80Buf* pBuf = p->pBuf;
    if (pBuf)
    {
        pBuf->pCur = pBuf->pBegin;
        pBuf->n1C = 0;
    }
}
