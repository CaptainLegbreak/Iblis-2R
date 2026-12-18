void sub_0000000140A36670(void* pObject, const char* szText, int nLength);   // 0x0000000140A36670

// 0x0000000140A34F80
void* sub_0000000140A34F80(void* pObject, const char* szText, int nLength)
{
    if (szText && *szText && nLength)
    {
        sub_0000000140A36670(pObject, szText, nLength);
    }

    return pObject;
}
