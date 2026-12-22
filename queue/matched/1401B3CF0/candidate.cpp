// Forwards the second and third arguments to sub_00000001401B1530.
void sub_00000001401B1530(void* pSource, unsigned int nHandle);   // 0x00000001401B1530

// 0x00000001401B3CF0
void sub_00000001401B3CF0(void* pUnused, void* pValue, int nValue)
{
    return sub_00000001401B1530(pValue, nValue);
}
