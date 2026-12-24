void sub_0000000140A47DD0(void* pTarget, void* pData, int nFlags);   // 0x0000000140A47DD0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140A93470
void sub_0000000140A93470(void* pThis, void* pTarget)
{
    sub_0000000140A47DD0(pTarget, (char*)pThis + 0x20, 0);
}
