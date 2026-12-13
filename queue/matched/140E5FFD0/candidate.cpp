void sub_00000001400023FD(char* pDest, int nCount, void* pContext);   // 0x00000001400023FD

// 0x0000000140E5FFD0
void sub_0000000140E5FFD0(char* pBase, int nCount, void* pContext)
{
    sub_00000001400023FD(pBase + nCount * 4, nCount, pContext);
    sub_00000001400023FD(pBase + nCount * 8, nCount, pContext);
    sub_00000001400023FD(pBase + nCount * 12, nCount, pContext);
}
