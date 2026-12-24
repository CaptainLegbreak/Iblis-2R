void sub_0000000140B9BF50(void* pArg, int nValue);   // 0x0000000140B9BF50

// Forwards to 0x140B9BF50 with the int argument 2 points to.
// 0x0000000140BA0A50
void sub_0000000140BA0A50(void* pArg, const int* pValue)
{
    sub_0000000140B9BF50(pArg, *pValue);
}
