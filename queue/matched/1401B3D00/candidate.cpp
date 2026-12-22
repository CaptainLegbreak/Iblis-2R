// Forwards the second and third arguments to sub_00000001401B17D0.
void sub_00000001401B17D0(void* pSource, unsigned int nHandle);   // 0x00000001401B17D0

// 0x00000001401B3D00
void sub_00000001401B3D00(void* pUnused, void* pValue, int nValue)
{
    return sub_00000001401B17D0(pValue, nValue);
}
