void sub_00000001406BFF80(void* pArg0, void* pArg1, int nValue);   // 0x00000001406BFF80

// Forwards to 0x1406BFF80 with the value argument 3 points to.
// 0x00000001406C2470
void sub_00000001406C2470(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001406BFF80(pArg0, pArg1, *pValue);
}
