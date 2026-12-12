// 0x0000000140A0D910
int sub_0000000140A0D910(void* pThis, int nPos, int nSize)
{
    if (nPos >= 0)
    {
        int n = (nPos + nSize + 0x3F) & ~0x3F;
        return n >= 0 ? n : 0;
    }

    int n = -((nSize - nPos + 0x3F) & ~0x3F);
    return n > 0 ? 0 : n;
}
