void sub_00000001406C0930(void* pArg0, void* pArg1, int nValue);   // 0x00000001406C0930

// Forwards to 0x1406C0930 with the value argument 3 points to.
// 0x00000001406C2410
void sub_00000001406C2410(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001406C0930(pArg0, pArg1, *pValue);
}
