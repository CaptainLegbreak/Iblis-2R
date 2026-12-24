struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct sub_00000001410C3480_Stream
{
    unsigned char aUnknown00[0x50];
    unsigned long long nPosition;
    unsigned char aUnknown58[0x18];
    void* pSource;
};

// 0x00000001410C3480
unsigned long long sub_00000001410C3480(void* pBuffer, unsigned long long nSize, unsigned long long nCount, sub_00000001410C3480_Stream* pStream)
{
    unsigned long long nBytes = nSize * nCount;
    sub_00000001402DD770((sub_00000001402DD770_Stream*)pStream->pSource, (const char*)pBuffer, nBytes);
    pStream->nPosition += nBytes;
    return nBytes;
}
