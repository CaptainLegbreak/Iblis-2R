void sub_00000001406C04B0(void* pArg0, void* pArg1, int nValue);   // 0x00000001406C04B0

// Forwards to 0x1406C04B0 with the value argument 3 points to.
// 0x00000001406C2440
void sub_00000001406C2440(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001406C04B0(pArg0, pArg1, *pValue);
}
