// 0x000000014099ACD0
int sub_000000014099ACD0(void* pThis, int nPos, int nSize)
{
    if (nPos >= 0)
    {
        int n = (nPos + nSize) & ~0x3F;
        return n >= 0 ? n : 0;
    }

    int n = -((nSize - nPos) & ~0x3F);
    return n > 0 ? 0 : n;
}
