void sub_00000001406513D0(void* pArg0, void* pArg1, int nValue);   // 0x00000001406513D0

// Forwards to 0x1406513D0 with the value argument 3 points to.
// 0x0000000140652AE0
void sub_0000000140652AE0(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001406513D0(pArg0, pArg1, *pValue);
}
