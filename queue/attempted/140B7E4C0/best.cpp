struct Buffer_140B7E4C0
{
    void* p00;
    unsigned long long nPos;                // 0x08
    unsigned long long nEnd;                // 0x10
    char aData[1];                          // 0x18
};

struct Stream_140B7E4C0
{
    char aUnknown00[0xA0];
    Buffer_140B7E4C0 buffer;                // 0xA0
};

// Copies up to nCount buffered bytes, stopping after the first byte with the high bit set (which stays unread);
// -2 for a zero count, -1 when that byte came first.
// 0x0000000140B7E4C0
long long sub_0000000140B7E4C0(char* pOut, unsigned long long nCount, void* pUnused, Stream_140B7E4C0* pStream)
{
    Buffer_140B7E4C0* pBuffer = &pStream->buffer;
    unsigned long long nAvailable = pBuffer->nEnd - pBuffer->nPos;
    if (!nCount)
        return -2;
    if (nCount > nAvailable)
        nCount = nAvailable;
    unsigned long long i = 0;
    while (i < nCount)
    {
        char c = pBuffer->aData[pBuffer->nPos];
        *pOut++ = c;
        if (c < 0)
            return i ? i : -1;
        pBuffer->nPos++;
        i++;
    }
    return i;
}
