void sub_0000000140650640(void* pArg0, void* pArg1, int nValue);   // 0x0000000140650640

// Forwards to 0x140650640 with the value argument 3 points to.
// 0x0000000140652B90
void sub_0000000140652B90(void* pArg0, void* pArg1, const int* pValue)
{
    sub_0000000140650640(pArg0, pArg1, *pValue);
}
