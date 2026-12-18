void* sub_0000000140CCB7A0(void* pObject, bool* pValue);   // 0x0000000140CCB7A0

// 0x00000001412943E0
void* sub_00000001412943E0(void* pObject, int* pValue)
{
    bool bValue = *pValue != 0;
    void* pResult = sub_0000000140CCB7A0(pObject, &bValue);
    *pValue = bValue;
    return pResult;
}
