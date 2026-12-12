void sub_00000001406C0D10(void* pArg0, void* pArg1, int nValue);   // 0x00000001406C0D10

// Forwards to 0x1406C0D10 with the value argument 3 points to.
// 0x00000001406C23E0
void sub_00000001406C23E0(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001406C0D10(pArg0, pArg1, *pValue);
}
