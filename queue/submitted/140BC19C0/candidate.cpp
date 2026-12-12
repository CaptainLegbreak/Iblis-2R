struct CharBuffer
{
    void* pVtbl;               // 0x00
    char* pBegin;              // 0x08
    char* pCursor;             // 0x10
    unsigned long long nSize;  // 0x18
};

// 0x0000000140BC19C0
void sub_0000000140BC19C0(CharBuffer* pBuffer, const char* pSource, unsigned long long nCount)
{
    while (nCount--)
    {
        if ((unsigned long long)(pBuffer->pCursor - pBuffer->pBegin) >= pBuffer->nSize)
            return;
        *pBuffer->pCursor = *pSource++;
        ++pBuffer->pCursor;
    }
}
