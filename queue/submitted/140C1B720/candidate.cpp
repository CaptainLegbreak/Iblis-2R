void sub_0000000140C16C20(void* pArg, int nValue);   // 0x0000000140C16C20

// Forwards to 0x140C16C20 with the int argument 2 points to.
// 0x0000000140C1B720
void sub_0000000140C1B720(void* pArg, const int* pValue)
{
    sub_0000000140C16C20(pArg, *pValue);
}
