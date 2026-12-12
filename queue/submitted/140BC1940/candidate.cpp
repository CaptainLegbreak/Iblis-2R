struct WideBuffer
{
    void* pVtbl;                 // 0x00
    unsigned short* pBegin;      // 0x08
    unsigned short* pCursor;     // 0x10
    unsigned long long nSize;    // 0x18
};

// 0x0000000140BC1940
void sub_0000000140BC1940(WideBuffer* pBuffer, const unsigned short* pSource, unsigned long long nCount)
{
    while (nCount--)
    {
        if ((unsigned long long)(pBuffer->pCursor - pBuffer->pBegin) >= pBuffer->nSize)
            return;
        *pBuffer->pCursor = *pSource++;
        ++pBuffer->pCursor;
    }
}
