// Calls sub_00000001410FFDD0 with the referenced value when it is not zero.
void sub_00000001410FFDD0(void* pObject, int nValue);   // 0x00000001410FFDD0

// 0x00000001410FFDC0
void sub_00000001410FFDC0(void* pObject, const int* pValue)
{
    if (int nValue = *pValue)
    {
        sub_00000001410FFDD0(pObject, nValue);
    }
}
