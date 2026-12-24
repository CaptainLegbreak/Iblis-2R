// Stores whether the referenced value differs from 1 in the global at 0x1418F8E14.
extern int g_00000001418F8E14;   // 0x00000001418F8E14

// 0x00000001401435A0
void sub_00000001401435A0(void* pUnused, const int* pValue)
{
    g_00000001418F8E14 = *pValue != 1;
}
