void sub_0000000140C17100(void* pArg, int nValue);   // 0x0000000140C17100

// Forwards to 0x140C17100 with the int argument 2 points to.
// 0x0000000140C1B700
void sub_0000000140C1B700(void* pArg, const int* pValue)
{
    sub_0000000140C17100(pArg, *pValue);
}
