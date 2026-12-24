void sub_000000014057D390(void* pArg0, void* pArg1, int nValue);   // 0x000000014057D390

// Forwards to 0x14057D390 with the value argument 3 points to.
// 0x000000014057F130
void sub_000000014057F130(void* pArg0, void* pArg1, const int* pValue)
{
    sub_000000014057D390(pArg0, pArg1, *pValue);
}
