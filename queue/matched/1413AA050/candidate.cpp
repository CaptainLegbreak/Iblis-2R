struct sub_0000000141438E80Buf
{
    void* pCur;
    void* pBegin;
    char pad10[0xC];
    int n1C;
};

struct sub_00000001413AA050Strc
{
    void* p0;
    sub_0000000141438E80Buf* pBuf;
};

// 0x00000001413AA050
void sub_00000001413AA050(sub_00000001413AA050Strc* p, const int* pCount)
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
