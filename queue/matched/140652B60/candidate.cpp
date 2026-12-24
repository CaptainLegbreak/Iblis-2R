void sub_0000000140650B70(void* pArg0, void* pArg1, int nValue);   // 0x0000000140650B70

// Forwards to 0x140650B70 with the value argument 3 points to.
// 0x0000000140652B60
void sub_0000000140652B60(void* pArg0, void* pArg1, const int* pValue)
{
    sub_0000000140650B70(pArg0, pArg1, *pValue);
}
