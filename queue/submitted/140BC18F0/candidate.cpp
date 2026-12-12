struct sub_0000000140BC18F0_Buffer
{
    unsigned char aUnknown00[8];
    char* pBegin;
    char* pCursor;
    unsigned long long nCapacity;
    unsigned long long nTotal;
};

// 0x0000000140BC18F0
void sub_0000000140BC18F0(sub_0000000140BC18F0_Buffer* pBuffer, char cValue, unsigned long long nCount)
{
    pBuffer->nTotal += nCount;
    if (pBuffer->pBegin == nullptr)
    {
        return;
    }
    while (nCount != 0)
    {
        --nCount;
        if (static_cast<unsigned long long>(pBuffer->pCursor - pBuffer->pBegin) >= pBuffer->nCapacity)
        {
            return;
        }
        *pBuffer->pCursor = cValue;
        ++pBuffer->pCursor;
    }
}
