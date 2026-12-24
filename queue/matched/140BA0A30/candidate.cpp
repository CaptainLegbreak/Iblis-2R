void sub_0000000140B9C430(void* pArg, int nValue);   // 0x0000000140B9C430

// Forwards to 0x140B9C430 with the int argument 2 points to.
// 0x0000000140BA0A30
void sub_0000000140BA0A30(void* pArg, const int* pValue)
{
    sub_0000000140B9C430(pArg, *pValue);
}
