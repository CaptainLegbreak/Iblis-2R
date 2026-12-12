// 0x0000000140ACDFE0
void* sub_0000000140ACDFE0(void* pUnused, int nMin, void* pUnused2, void* pData, int nCount, int* pOutCount)
{
    if (nMin >= 1 && nCount >= nMin)
    {
        *pOutCount = nCount;
        return pData;
    }
    *pOutCount = 0;
    return nullptr;
}
