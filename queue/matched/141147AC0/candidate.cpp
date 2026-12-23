struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct sub_0000000141147AC0_Stream
{
    unsigned char aUnknown00[0x50];
    unsigned long long nPosition;
    unsigned char aUnknown58[0x18];
    void* pSource;
};

// 0x0000000141147AC0
unsigned long long sub_0000000141147AC0(void* pBuffer, unsigned long long nSize, unsigned long long nCount, sub_0000000141147AC0_Stream* pStream)
{
    unsigned long long nBytes = nSize * nCount;
    sub_0000000140326C60((sub_0000000140326C60_Stream*)pStream->pSource, (const char*)pBuffer, nBytes);
    pStream->nPosition += nBytes;
    return nBytes;
}
