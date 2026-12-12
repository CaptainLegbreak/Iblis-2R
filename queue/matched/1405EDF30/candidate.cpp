void sub_00000001405EBFE0(void* pArg0, void* pArg1, int nValue);   // 0x00000001405EBFE0

// Forwards to 0x1405EBFE0 with the value argument 3 points to.
// 0x00000001405EDF30
void sub_00000001405EDF30(void* pArg0, void* pArg1, const int* pValue)
{
    sub_00000001405EBFE0(pArg0, pArg1, *pValue);
}
