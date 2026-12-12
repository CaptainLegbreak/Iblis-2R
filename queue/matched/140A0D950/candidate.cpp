// 0x0000000140A0D950
int sub_0000000140A0D950(void* pThis, int nPos, int nSize)
{
    if (nPos >= 0)
    {
        int n = (nPos + nSize + 0x10) & ~0x1F;
        return n >= 0 ? n : 0;
    }

    int n = -((nSize - nPos + 0x10) & ~0x1F);
    return n > 0 ? 0 : n;
}
