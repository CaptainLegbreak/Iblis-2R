// Passes whether the referenced value is non-zero to sub_00000001401ABBA0.
void sub_00000001401ABBA0(bool bValue);   // 0x00000001401ABBA0

// 0x00000001401ABE80
void sub_00000001401ABE80(void* pUnused, const int* pValue)
{
    return sub_00000001401ABBA0(*pValue != 0);
}
