void sub_0000000140AC1B60(void* pTarget, void* pData, int nFlags);   // 0x0000000140AC1B60
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140B0D200
void sub_0000000140B0D200(void* pThis, void* pTarget)
{
    sub_0000000140AC1B60(pTarget, (char*)pThis + 0x20, 0);
}
