int sub_00000001409EE600(void* pArg1, void* pArg2, void** ppResult); // 0x00000001409EE600
// iblis: differs the status in eax is returned to the caller here

// 0x00000001409E4970
int sub_00000001409E4970(void* p1, void* p2, char* pBuffer, unsigned int nSize)
{
    void* pResult;
    int nResult = sub_00000001409EE600(p1, p2, &pResult);
    if (nResult)
        return nResult;
    const char* pText = (const char*)pResult;
    while (nSize > 1 && *pText)
    {
        *pBuffer++ = *pText++;
        --nSize;
    }
    *pBuffer = 0;
    return nResult;
}
