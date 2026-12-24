void sub_0000000140650FF0(void* pArg0, void* pArg1, int nValue);   // 0x0000000140650FF0

// Forwards to 0x140650FF0 with the value argument 3 points to.
// 0x0000000140652B30
void sub_0000000140652B30(void* pArg0, void* pArg1, const int* pValue)
{
    sub_0000000140650FF0(pArg0, pArg1, *pValue);
}
