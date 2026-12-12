// Stores whether the referenced value differs from 1 in the global at 0x1419E7D94.
extern int g_00000001419E7D94;   // 0x00000001419E7D94

// 0x0000000140171D40
void sub_0000000140171D40(void* pUnused, const int* pValue)
{
    g_00000001419E7D94 = *pValue != 1;
}
